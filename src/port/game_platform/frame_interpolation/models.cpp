#include "game_platform/frame_interpolation/internal.h"
#include "game_platform/frame_interpolation/part_meshes.h"
#include "game_platform/drawing/map_tile.h"

extern "C" {
#include "mesh.h"
#include "model_drawing_work.h"
}

namespace frame_interpolation {

namespace {

// The geometry chip's NCLIP on the corners' screen places, where more than 0 faces the camera
int nclip(const ScreenPoint& a, const ScreenPoint& b, const ScreenPoint& c)
{
    return to_int((b.y - c.y) * a.x + ((c.y - a.y) * b.x + (a.y - b.y) * c.x));
}

// A corner's distance as the chip keeps it
int gte_depth(float depth)
{
    return std::clamp(whole(depth), 0, 0xFFFF);
}

// Characters and things the game places partly under the ground, which the PS1 draws over it since the ground comes
// first
struct ModelDepthRule {
    int list;  // OBJECT_ACTORS, or OBJECT_MODELS for one of the stage's own models
    uint8_t stage;
    uint8_t type;
    DepthRule rule;
};
constexpr ModelDepthRule kModelDepthRules[] = {
    {OBJECT_ACTORS, 0x54, 0x0B, DepthRule::kByGameOrder},  // the ending's Servbot, a third of him under the grass
    {OBJECT_MODELS, 0x37, 0x40, DepthRule::kByGameOrder},  // Nino Ruins C's water key, its lower half under the floor
    {OBJECT_ACTORS, 0x25, 0x09, DepthRule::kByGameOrder},  // Tron in Pokte Village's scenes, behind a floor the game draws first
    {OBJECT_ACTORS, 0x2F, 0x4D, DepthRule::kOnFloor},  // Rimblemenji's goo in Calinca Ruins C
    {OBJECT_ACTORS, 0x58, 0x4D, DepthRule::kOnFloor},  // Rimblemenji's goo in Mother Zone E
};

DepthRule depth_rule_of(const void* owner)
{
    int size = 0;
    const int list = ObjectList(owner, &size);
    const EntityBody* const body = static_cast<const EntityBody*>(owner);
    for (const ModelDepthRule& listed : kModelDepthRules) {
        if (listed.list == list && listed.stage == g_gameplayState.location.bytes.stage && listed.type == body->type &&
            (list == OBJECT_ACTORS || (body->spawnFlags & SPAWN_STAGE_TYPE))) {
            return listed.rule;
        }
    }
    return DepthRule::kTrueDepth;
}

// How far away the floor a part stands on is at a point of the screen
float floor_distance(const View& view, const Camera& camera, const ScreenPoint& at, bool whole_pixels)
{
    const Vec3 down{view.turn[1], view.turn[4], view.turn[7]};
    const float height = dot(down, vec(view.place));
    float fall = down.x * (at.x - float(camera.center_x)) + down.y * (at.y - float(camera.center_y)) +
                 down.z * float(camera.h);
    if (whole_pixels) {
        // The floor can be up to a pixel off
        fall += std::abs(down.x) + std::abs(down.y);
    }
    return height > 0 && fall > 0 ? height * float(camera.h) / fall : std::numeric_limits<float>::max();
}

struct DrawnCorner {
    ScreenPoint at;
    float depth;
    uint32_t color;
    uint16_t uv;
};

// A part as DrawMesh, DrawMeshWithFog and MegaMan's EmitPlayerModelGeometry draw it. `polygons` counts the model's
// polygons so far.
void make_part(const uint32_t* colors, const Part& part, const Camera& camera, const View& view, int item,
               int fog_step, bool keep, const uint16_t* shared_planes, bool on_floor, PartPoints& points,
               uint32_t& polygons, std::vector<Shape>& shapes)
{
    const int shift = corner_shift(part);
    const uint32_t* words = corner_words(part);
    const bool whole_pixels = view.exact || g_chipCorners;
    const float near = NearCutDistance(float(camera.h));
    auto on_chip = [&](uint32_t n) {
        return ScreenPoint{float(int16_t(points.chip[n])), float(int16_t(points.chip[n] >> 16))};
    };
    // In true perspective
    auto on_screen = [&](float x, float y, float z) {
        return ScreenPoint{x * float(camera.h) / z + float(camera.center_x),
                           y * float(camera.h) / z + float(camera.center_y)};
    };
    // Three at a time, as the game's RTPT turns them, even past the last corner
    for (uint32_t n = 0; n < part.corners; n += 3) {
        for (uint32_t k = 0; k < 3 && n + k < kListSize; ++k) {
            int16_t corner[3];
            decode_corner(words[n + k], shift, corner);
            Vertex& place = points.view[n + k];
            in_view(view, corner, place);
            ProjectScreenPoint(whole(place.x), whole(place.y), whole(place.z), camera.h, camera.center_x,
                               camera.center_y, &points.chip[n + k]);
            points.depth[n + k] = perspective_depth(place.z, camera);
            if (whole_pixels) {
                points.put(n + k, on_chip(n + k));
            } else if (place.z >= near) {
                points.put(n + k, on_screen(place.x, place.y, place.z));
            } else {
                points.put(n + k, perspective(place, camera, points.depth[n + k], false));
            }
        }
    }
    // Keeps corners for the model's later parts and takes those its earlier parts kept
    if (part.shares_corners()) {
        auto copy = [&](uint32_t to, uint32_t from) {
            points.put(to, points.at(from));
            points.chip[to] = points.chip[from];
            points.view[to] = points.view[from];
        };
        for_shared_corners(
            part, colors, part.corners, [&](uint32_t n, int shared) { copy(uint32_t(shared), n); },
            [&](uint32_t n, int shared) { copy(n, uint32_t(shared)); });
    }
    const bool player = part.kind == MODEL_PART_PLAYER;
    const bool fogged = part.kind == MODEL_PART_FOGGED_MESH;
    const int depths = SceneDepths();
    const int step = 1 << camera.map_scale_shift, decal_step = 4 * step;
    auto add = [&](const DrawnCorner* corners, int count, int place, uint8_t decal, uint32_t info, uint32_t source,
                   uint16_t first_plane, uint16_t second_plane) {
        const uint32_t texture = part.textures[(info >> 28) & 3];
        Shape& shape = new_shape(shapes, place, item, count == 3 ? 9 : 12);
        shape.decal = decal;
        shape.shared_plane[0] = first_plane;
        shape.shared_plane[1] = count == 4 ? second_plane : 0;
        shape.fog_step = int8_t(fog_step);
        shape.source = source;
        shape.left_out = 0;  // draw has left out what the PS1 does
        shape.floats = true;
        uint32_t* p = shape.packet;
        for (int i = 0; i < count; ++i) {
            uint32_t color = corners[i].color;
            if (fogged) {
                const int weight = int16_t(gte_depth(corners[i].depth) >> camera.map_scale_shift);
                color = depth_cue(color, camera.far_color, weight);
            }
            p[1 + 3 * i] = color;
            p[3 + 3 * i] = corners[i].uv;
            shape.x[i] = corners[i].at.x;
            shape.y[i] = corners[i].at.y;
            shape.distance[i] = corners[i].depth;
            if (on_floor) {
                const float floor = floor_distance(view, camera, corners[i].at, whole_pixels);
                shape.distance[i] = std::min(corners[i].depth, floor - float(decal_step));
            }
        }
        p[1] |= (part.flags & MODEL_DRAW_SEMI_TRANSPARENT) |
                (kPolygon | kShaded | kTextured | (count == 3 ? 0 : kFourCorners)) << 24;
        p[3] |= (texture & 0xFFFF0000) | (part.flags & MODEL_DRAW_FOG_LEVEL);
        p[6] |= (texture + part.extra_page) << 16 | (part.flags & MODEL_DRAW_BLEND_MODE);
    };
    // Flat faces count too outside the game's arithmetic, and the chip's winding decides behind the camera
    auto faces = [&](uint32_t a, uint32_t b, uint32_t c) {
        const bool behind = points.view[a].z <= 0 || points.view[b].z <= 0 || points.view[c].z <= 0;
        const int area = behind ? nclip(on_chip(a), on_chip(b), on_chip(c))
                                : nclip(points.at(a), points.at(b), points.at(c));
        return view.exact ? area > 0 : area >= 0;
    };
    static const int kAroundTriangle[3] = {0, 1, 2}, kAroundQuad[4] = {0, 1, 3, 2};
    // `index` in the PS1's order, `around` the order of the corners around the polygon
    auto draw = [&](const uint32_t* index, const int* around, int count, uint32_t info, const MeshPolygon& polygon,
                    uint32_t source, bool facing) {
        int sum = 0;
        for (int i = 0; i < count; ++i) {
            sum += gte_depth(points.depth[index[i]]);
        }
        // AVSZ3 and AVSZ4 with the factors InitGeom gives them
        int place = (count == 3 ? sum * 341 : sum * 256) >> 12;
        uint8_t decal = 0;
        if ((info & MESH_POLYGON_NEARER) && place >= step) {
            place -= step;
            decal = player ? 0 : uint8_t(decal_step);
        }
        // MegaMan's shapes are made wherever he is drawn
        if (!player && (!keep || place >= depths)) {
            return;
        }
        // The triangles the PS1 leaves out by the chip's corners, so a four-cornered face may keep one half
        uint32_t screen[4];
        for (int i = 0; i < count; ++i) {
            screen[i] = points.chip[index[i]];
        }
        const uint32_t left_out = TrianglesLeftOut(screen, size_t(count), 1);
        if (left_out == (count == 4 ? 3u : 1u)) {
            return;
        }
        const bool four = count == 4;
        uint16_t planes[2] = {};
        if (shared_planes) {
            planes[0] = shared_planes[2 * (source - 1)];
            planes[1] = four ? shared_planes[2 * (source - 1) + 1] : planes[0];
        }
        uint32_t half[3];
        int corner_of[4] = {0, 1, 2, 3};
        if (left_out) {
            const int first = left_out == 1 ? 1 : 0;
            planes[0] = planes[1] = planes[first];
            for (int i = 0; i < 3; ++i) {
                half[i] = index[first + i];
                corner_of[i] = first + i;
            }
            index = half;
            around = kAroundTriangle;
            count = 3;
        }
        const bool own = part.own_colors() && !(info & MESH_POLYGON_NO_VERTEX_COLORS);
        DrawnCorner corners[4];
        int nearer = 0;
        bool behind = false;
        for (int i = 0; i < count; ++i) {
            const uint32_t n = index[i];
            uint32_t color = part.default_color;
            if (own) {
                color = n < part.corners ? colors[n] : 0;
                color = player ? color : color & 0xFFFFFF;
            }
            corners[i] = {points.at(n), points.depth[n], color, uint16_t(polygon.uv[corner_of[i]] + part.extra_uv)};
            nearer += !whole_pixels && points.view[n].z < near;
            behind = behind || points.view[n].z <= 0;
        }
        if (nearer == 0) {
            if (facing) {
                add(corners, count, place, decal, info, source, planes[0], planes[1]);
            }
            return;
        }
        if (nearer == count) {
            return;
        }
        // The pieces of a face cut at the camera lie in its plane when the whole face does
        const uint16_t plane = planes[0] == planes[1] ? planes[0] : 0;
        TilePoint ring[4], cut[5];
        for (int i = 0; i < count; ++i) {
            const Vertex& in_front = points.view[index[around[i]]];
            ring[i] = {{in_front.x, in_front.y, in_front.z}, 0, corners[around[i]].color, corners[around[i]].uv};
        }
        const int kept = CutAtNear(ring, count, near, cut);
        if (kept < 3) {
            return;
        }
        DrawnCorner left[5];
        for (int i = 0; i < kept; ++i) {
            const float z = cut[i].view[2];
            left[i] = {on_screen(cut[i].view[0], cut[i].view[1], z), z, cut[i].color, cut[i].texel};
        }
        if (behind) {
            if (!facing) {
                return;
            }
        } else {
            float area = 0;
            for (int i = 1; i + 1 < kept; ++i) {
                area += float(nclip(left[0].at, left[i].at, left[i + 1].at));
            }
            if (area < 0 && !(four && (info & MESH_POLYGON_NEARER))) {
                return;
            }
        }
        if (kept == 3) {
            add(left, 3, place, decal, info, source, plane, plane);
            return;
        }
        const DrawnCorner quad[4] = {left[0], left[1], left[kept - 1], left[2]};
        add(quad, 4, place, decal, info, source, plane, plane);
        if (kept == 5) {
            const DrawnCorner rest[3] = {left[2], left[3], left[4]};
            add(rest, 3, place, decal, info, source, plane, plane);
        }
    };
    for_each_polygon(part, [&](const MeshPolygon& polygon, const uint32_t* index, int count) {
        const uint32_t source = ++polygons;
        const uint32_t info = polygon.info;
        if (count == 3) {
            draw(index, kAroundTriangle, 3, info, polygon, source, faces(index[0], index[1], index[2]));
        } else {
            // Or by its other half, since a face can lie flat along its first 3 corners in whole pixels
            draw(index, kAroundQuad, 4, info, polygon, source,
                 (info & MESH_POLYGON_NEARER) || faces(index[0], index[1], index[2]) ||
                     (!view.exact && faces(index[1], index[3], index[2])));
        }
    });
}

}  // namespace

void make_model(const GameFrame& frame, size_t i, bool exact, bool moving, bool parts_move, PartPoints& points,
                std::vector<Shape>& shapes)
{
    const Item& item = frame.items[i];
    const ModelParts& model = frame.model_parts[frame.list_indexes[i]];
    uint32_t polygons = 0;
    const uint16_t* const shared_planes =
        frame.shared_planes.empty() ? nullptr : frame.shared_planes.data() + 2 * model.first_polygon;
    for (size_t p = model.first_part; p < model.first_part + model.part_count; ++p) {
        const Part& part = frame.parts[p];
        const View view =
            moving ? model_view(model, part, parts_move && model.paired) : part_view(model.camera, part, exact);
        make_part(frame.colors.data() + part.colors, part, model.camera, view, int(i), item.fog_step, item.made_here,
                  shared_planes, item.depth_rule == DepthRule::kOnFloor, points, polygons, shapes);
    }
}

}  // namespace frame_interpolation

extern "C" {

void AddFIModelPart(const void* mesh, const void* model_data, const void* textures, const void* turn, const void* place,
                    int kind)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    frame.points_skipped = true;
    if (frame.parts.size() == frame.first_part) {
        frame.camera = current_camera();
        frame.model_first = next_packet();
    }
    Part part{};
    part.kind = kind;
    part.joint = turn;
    part.mesh = static_cast<const uint32_t*>(mesh);
    part.model_data = static_cast<const uint8_t*>(model_data);
    std::memcpy(part.turn, turn, sizeof(part.turn));
    std::memcpy(part.place, place, sizeof(part.place));
    std::memcpy(part.textures, textures, sizeof(part.textures));
    part.flags = uint32_t(g_modelDrawFlags);
    part.default_color = g_modelDefaultColor;
    part.extra_uv = g_modelExtraUvOffset;
    part.extra_page = g_modelExtraTpage;
    part.corners = (part.mesh[kMeshCounts] >> 16) & 0xFF;
    part.colors = frame.colors.size();
    // The game reads colors and sharing codes only for parts that use them, so a mesh may have no room for them
    if (kind == MODEL_PART_PLAYER) {
        const auto* colors = reinterpret_cast<const uint32_t*>(part.model_data + part.mesh[kMeshColors]);
        const auto* codes = reinterpret_cast<const uint32_t*>(part.model_data + part.mesh[kMeshCodes]);
        if (part.own_colors()) {
            frame.colors.insert(frame.colors.end(), colors, colors + part.corners);
        } else {
            frame.colors.resize(frame.colors.size() + part.corners);
        }
        if (part.shares_corners()) {
            frame.colors.insert(frame.colors.end(), codes, codes + part.corners);
        } else {
            frame.colors.resize(frame.colors.size() + part.corners);
        }
    } else {
        const uint32_t* colors = g_modelVertexColors;
        if ((part.own_colors() || part.shares_corners()) && colors) {
            frame.colors.insert(frame.colors.end(), colors, colors + part.corners);
        } else {
            frame.colors.resize(frame.colors.size() + part.corners);
        }
    }
    frame.parts.push_back(part);
}

void HookModelPackets(const void* owner, int fogStep)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    frame.points_skipped = false;
    const size_t parts = frame.parts.size() - frame.first_part;
    if (parts == 0) {
        return;
    }
    add_item(frame, ItemKind::kModel, frame.model_parts.size(), owner, frame.model_first, next_packet(), fogStep, true)
        .depth_rule = depth_rule_of(owner);
    ModelParts& model = frame.model_parts.emplace_back();
    model.camera = frame.camera;
    model.first_part = frame.first_part;
    model.part_count = parts;
    model.first = frame.model_first;
    model.key.owner = owner;
    model.key.generation = generation_of(owner);
    frame.first_part = frame.parts.size();
}

}  // extern "C"
