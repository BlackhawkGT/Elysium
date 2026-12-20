#include "game_platform/frame_interpolation/internal.h"

#include <cstdlib>

namespace frame_interpolation {

namespace {

// The area's fog step for a place in the 3D ordering table. The farther view reaches past the table's last step, which
// stays.
int map_fog_step(const std::array<uint16_t, 32>& levels, int place, int map_scale_shift)
{
    return levels[size_t(std::clamp(place >> (map_scale_shift + 7), 0, 31))];
}

// The light that ripples over the map near the camera, added to a corner's shade
uint32_t light_ripple(const MapDraw& draw, const int16_t* corner, int depth, uint32_t shade)
{
    const auto* pattern = reinterpret_cast<const int8_t*>(g_lightPattern);
    const int x = ((corner[0] + int16_t(draw.light_scroll_x)) >> 4) + (corner[1] >> 3);
    const int z = (int16_t(draw.light_scroll_z) + corner[2]) >> 4;
    const int inner = (pattern[x & 0xFF] + pattern[z & 0xFF]) & 0xFF;
    const int ripple = (pattern[inner] >> 1) * (draw.light_distance - (depth >> 2)) / int(draw.light_distance);
    return uint32_t(ripple + int(shade)) & 0xFF;
}

uint32_t gray(uint32_t shade)
{
    return (shade << 8 | shade) << 8 | shade;
}

// The lava's glow in the Saul Kada Ruins (UpdateSaulKadaRuinsSceneColors), where corners below a height take a reddish
// color that moves in a slow wave
void lava_glow(const MapDraw& draw, const int16_t (*corners)[3], uint32_t* colors)
{
    const unsigned shift = draw.map_scale_shift;
    for (int i = 0; i < 4; ++i) {
        const int height = corners[i][1];
        if (height <= int32_t(0xFFFFFC01u << shift)) {
            continue;
        }
        const int index = (((corners[i][0] + corners[i][2]) >> 5) + draw.frame_counter * 2) & 63;
        const int value = std::abs(((-height) >> shift) + (g_sinTable64[index] >> 6) - 448);
        const uint32_t red = uint8_t(0xFF - ((value >> 3) & 0x7F)), green = uint8_t(0x9F - ((value >> 5) & 0x1F));
        const uint32_t blue = uint8_t(0x8F - ((value >> 6) & 0x0F));
        colors[i] = (colors[i] & 0xFF000000) | blue << 16 | green << 8 | red;
    }
}

// Where map_tile adds the shapes of the game's polygon `source` of an item
struct MapShapes {
    MapPolygonDrawing drawing;
    int item;
    uint32_t source;
    std::vector<Shape>* shapes;
};

// A polygon as the map's drawers write it, a POLY_GT3 or POLY_GT4 with its corners in floats
void add_map_shape(void* to, const MapTilePolygon* polygon)
{
    const MapShapes& made = *static_cast<const MapShapes*>(to);
    const MapPolygonDrawing& drawing = made.drawing;
    const int count = polygon->count;
    Shape& shape =
        new_shape(*made.shapes, std::min(drawing.place, SceneDepths() - 1), made.item, count == 3 ? 9 : 12);
    shape.fog_step = int8_t(drawing.fogStep);
    shape.map_fog = true;
    shape.source = made.source;
    shape.left_out = 0;  // map_tile has left out or cut what the chip refuses
    shape.cut_further = polygon->cut_further != 0;
    shape.shared_plane[0] = polygon->shared_plane[0];
    shape.shared_plane[1] = polygon->shared_plane[1];
    shape.floats = true;
    uint32_t* p = shape.packet;
    for (int k = 0; k < count; ++k) {
        const MapTileCorner& corner = polygon->corners[k];
        p[1 + 3 * k] = corner.color;
        p[3 + 3 * k] = corner.texel;
        shape.x[k] = corner.x;
        shape.y[k] = corner.y;
        shape.distance[k] = corner.z;
    }
    p[1] |= drawing.blend | (kPolygon | kShaded | kTextured | (count == 3 ? 0 : kFourCorners)) << 24;
    p[3] |= (drawing.prim & 0xFFFF) << 16;
    p[6] |= drawing.prim & 0xFFFF0000u;
}

// The game links a polygon's pieces into their place at once, and the shapes at a place draw last made first, so a
// polygon's shapes are put from its last piece
void last_piece_first(std::vector<Shape>& shapes, size_t first)
{
    std::reverse(shapes.begin() + std::ptrdiff_t(first), shapes.end());
}

// Each number comes back in a register, so nothing just written is read back
void view_corner(const void* view, const int16_t corner[3], float out[3])
{
    for (int axis = 0; axis < 3; ++axis) {
        out[axis] = in_view_along(*static_cast<const View*>(view), corner, axis);
    }
}

// A ground tile, as the near and far tile drawers draw it, fogged or not
void make_tile(const MapDraw& draw, const View& view, const std::array<uint16_t, 32>& fog_levels, int item,
               std::vector<Shape>& shapes)
{
    const int shift = draw.map_scale_shift;
    const int size = 512 << shift;
    int order = (draw.attr >> 8) & 3;
    MapTile tile{};
    uint32_t color[4];
    const uint32_t shades = draw.shades;
    auto& world = tile.world;
    if (draw.attr & 0x2000) {
        world[3][0] = world[2][0] = int16_t((draw.cell_x - 64) * 512 << shift);
        world[3][2] = world[1][2] = int16_t((draw.cell_z - 64) * 512 << shift);
        world[0][0] = world[1][0] = int16_t(size + world[2][0]);
        world[0][2] = world[2][2] = int16_t(size + world[1][2]);
        color[2] = shades & 0xFF;
        color[0] = (shades >> 8) & 0xFF;
        color[3] = (shades >> 16) & 0xFF;
        color[1] = shades >> 24;
        order += 8;
    } else {
        world[2][0] = world[0][0] = int16_t((draw.cell_x - 64) * 512 << shift);
        world[3][2] = world[2][2] = int16_t((draw.cell_z - 64) * 512 << shift);
        world[3][0] = world[1][0] = int16_t(size + world[2][0]);
        world[0][2] = world[1][2] = int16_t(size + world[2][2]);
        color[0] = shades & 0xFF;
        color[1] = (shades >> 8) & 0xFF;
        color[2] = (shades >> 16) & 0xFF;
        color[3] = shades >> 24;
    }
    for (int i = 0; i < 4; ++i) {
        world[i][1] = draw.heights[i];
    }
    tile.to_view = view_corner;
    tile.view = &view;
    tile.h = draw.h;
    tile.center_x = draw.center_x;
    tile.center_y = draw.center_y;
    const bool shown = (draw.kind & MAP_DRAW_NEAR) ? NearTileTest(&tile, draw.near_distance)
                                                   : FarTileTest(&tile, draw.attr & 0x800);
    if (!shown) {
        return;
    }
    const int place = tile.place;
    for (int i = 0; i < 4; ++i) {
        if (place < draw.light_distance) {
            color[i] = light_ripple(draw, world[i], tile.depth[i], color[i]);
        }
        color[i] = gray(color[i]);
    }
    if (draw.kind & MAP_DRAW_COLOR_HOOK && draw.color_hook) {
        lava_glow(draw, world, color);
    }
    if (draw.kind & MAP_DRAW_FOGGED) {
        for (int i = 0; i < 4; ++i) {
            color[i] = depth_cue(color[i], draw.far_color, int16_t(tile.depth[i] >> shift));
        }
    }
    const uint32_t uvs[2] = {draw.tile_uvs, draw.tile_uvs + 0x1F001F00};
    uint16_t corner_uvs[4];
    std::memcpy(corner_uvs, uvs, sizeof(corner_uvs));
    uint16_t texels[4];
    uint8_t corner_order[4];
    for (int i = 0; i < 4; ++i) {
        corner_order[i] = g_tileCornerOrders[order].corners.indices[i];
        texels[i] = corner_uvs[corner_order[i]];
    }
    uint32_t palette = uint32_t(((draw.attr & 0x80) != 0) + 496) * 64 | (((draw.attr * 2) >> 4) & 8);
    int fog_step = -1;
    if (!(draw.attr & 0x20)) {
        fog_step = map_fog_step(fog_levels, place, shift);
        palette += uint32_t(fog_step);
    }
    MapShapes made{{place, fog_step, palette | uint32_t(draw.page) << 16, 0}, item, 1, &shapes};
    tile.add = add_map_shape;
    tile.shapes = &made;
    const size_t first = shapes.size();
    MapTilePolygons(&tile, draw.attr, color, texels, draw.quarter_textures, corner_order);
    last_piece_first(shapes, first);
}

// A corner of a map piece's mesh, as the drawers unpack it from its strip
void piece_corner(const MapDraw& draw, uint32_t word, int16_t* out)
{
    out[0] = int16_t((int(int8_t(word)) << draw.shift) + draw.origin[0]);
    out[1] = int16_t((int(int8_t(word >> 8)) << draw.shift) + draw.origin[1]);
    out[2] = int16_t((int(int8_t(word >> 16)) << draw.shift) + draw.origin[2]);
}

// Calls with each polygon of a map piece's strips in the drawers' order. Each strip polygon after the first takes the
// last two corners of the one before as its first two.
template <typename Each> void each_piece_polygon(const MapDraw& draw, Each each)
{
    const uint32_t* strips = draw.strips;
    uint32_t group_flags = draw.group_flags;
    uint8_t groups = draw.groups;
    int16_t world[4][3];
    do {
        if (!(group_flags & 1)) {
            const uint32_t* vertex = draw.defs + (strips[0] & 0xFFFF);
            uint32_t count = strips[0] >> 16;
            const uint32_t* uv = draw.defs + (strips[1] & 0xFFFF);
            const uint32_t* shade = draw.defs + (strips[1] >> 16);
            uint32_t remaining = 0;
            do {
                if (remaining == 0) {
                    for (int i = 0; i < 4; ++i) {
                        piece_corner(draw, vertex[i], world[i]);
                    }
                } else {
                    piece_corner(draw, vertex[0], world[2]);
                    piece_corner(draw, vertex[1], world[3]);
                }
                each(vertex, world, uv, *shade, remaining != 0);
                if (remaining == 0) {
                    remaining = vertex[2] >> 24;
                    vertex += 4;
                } else {
                    --remaining;
                    vertex += 2;
                }
                if (remaining != 0) {
                    std::memcpy(world[0], world[2], sizeof(world[0]));
                    std::memcpy(world[1], world[3], sizeof(world[1]));
                }
                uv += 2;
                shade += 1;
            } while (--count != 0);
        }
        group_flags >>= 1;
        strips += 2;
    } while (--groups != 0);
}

// A map piece's mesh as the 4 mesh drawers and the 4 polygon lists draw it
void make_piece(const MapDraw& draw, const View& view, const std::array<uint16_t, 32>& fog_levels,
                const uint16_t* shared_planes, int item, std::vector<Shape>& shapes)
{
    MapPieceLook look{};
    look.list = (draw.kind & MAP_DRAW_LIST) != 0;
    look.fogged = (draw.kind & MAP_DRAW_FOGGED) != 0;
    look.playerBox = (draw.kind & MAP_DRAW_PLAYER_BOX) != 0;
    look.quarters = (draw.kind & MAP_DRAW_QUARTERS) != 0;
    look.nearDistance = draw.near_distance;
    look.splitDistance = draw.split_distance;
    look.playerDepth = draw.player_depth;
    look.playerTopX = draw.player_top_x;
    look.playerTopY = draw.player_top_y;
    look.playerBottomX = draw.player_bottom_x;
    look.playerBottomY = draw.player_bottom_y;
    look.pages = draw.pages;
    look.fogSteps = fog_levels.data();
    look.scaleShift = draw.map_scale_shift;
    look.lightDistance = draw.light_distance;
    look.lightScrollX = int16_t(draw.light_scroll_x);
    look.lightScrollZ = int16_t(draw.light_scroll_z);
    look.farColor = draw.far_color;
    if ((draw.kind & MAP_DRAW_COLOR_HOOK) && draw.color_hook) {
        look.colorHook = [](const MapPieceLook* hooked, const int16_t world[4][3], uint32_t colors[4]) {
            lava_glow(*static_cast<const MapDraw*>(hooked->hookData), world, colors);
        };
        look.hookData = &draw;
    }
    MapShapes made{{}, item, 0, &shapes};
    // One for the whole piece, so a strip's polygon finds the corners of the one before in it
    MapTile polygon{};
    polygon.to_view = view_corner;
    polygon.view = &view;
    polygon.add = add_map_shape;
    polygon.shapes = &made;
    polygon.h = draw.h;
    polygon.center_x = draw.center_x;
    polygon.center_y = draw.center_y;
    each_piece_polygon(draw, [&](const uint32_t* vertex, const int16_t (*world)[3], const uint32_t* uv, uint32_t shade,
                                 bool continues) {
        const uint32_t source = ++made.source;
        std::memcpy(polygon.world, world, 4 * sizeof(*world));
        if (shared_planes) {
            polygon.shared_plane[0] = shared_planes[2 * (source - 1)];
            polygon.shared_plane[1] = shared_planes[2 * (source - 1) + 1];
        }
        const uint16_t texels[4] = {uint16_t(uv[0]), uint16_t(uv[0] >> 16), uint16_t(uv[1]), uint16_t(uv[1] >> 16)};
        const size_t first = shapes.size();
        MapPiecePolygon(&polygon, &look, vertex[0], vertex[1], texels, shade, continues, &made.drawing);
        last_piece_first(shapes, first);
    });
}

}  // namespace

void piece_corners(const MapDraw& draw, std::vector<std::array<int16_t, 3>>& corners)
{
    each_piece_polygon(draw, [&](const uint32_t*, const int16_t (*world)[3], const uint32_t*, uint32_t, bool) {
        for (int i = 0; i < 4; ++i) {
            corners.push_back({world[i][0], world[i][1], world[i][2]});
        }
    });
}

void make_map_item(const GameFrame& frame, size_t item, bool exact, bool moving, std::vector<Shape>& shapes)
{
    const Item& it = frame.items[item];
    const MapDraw& draw = frame.map[frame.list_indexes[item]];
    const View view = moving ? map_view(frame, it, draw) : gte_view(draw.turn, draw.place, exact);
    if (it.kind == ItemKind::kTile) {
        make_tile(draw, view, frame.fog_levels, int(item), shapes);
    } else {
        make_piece(draw, view, frame.fog_levels,
                   frame.shared_planes.empty() ? nullptr : frame.shared_planes.data() + 2 * draw.first_polygon,
                   int(item), shapes);
    }
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIMapTile(int cellX, int cellZ, int attr, int kind)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    MapDraw draw = current_map_draw(kind | MAP_DRAW_TILE);
    draw.cell_x = int16_t(cellX);
    draw.cell_z = int16_t(cellZ);
    draw.attr = int16_t(attr);
    const TileDrawWork* tile = g_mapTileWork;
    for (int i = 0; i < 4; ++i) {
        draw.heights[i] = tile->v[i].y;
    }
    draw.shades = g_currentMapCell->extra;
    draw.tile_uvs = g_mapTileUvs[attr & 0x1F];
    draw.quarter_textures = g_mapTileUvs[(attr & 0x1F) + 32];
    draw.page = g_polygonTpage;
    frame.map.push_back(draw);
    frame.map_first = next_packet();
}

void BeginFIMapPiece(const void* strips, int kind)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    MapDraw draw = current_map_draw(kind);
    draw.strips = static_cast<const uint32_t*>(strips);
    draw.defs = g_mapPieceDefs;
    draw.pages = g_mapMeshTexturePages;
    draw.groups = g_mapMeshGroupCount;
    draw.group_flags = g_mapDrawing.drawFlags;
    draw.shift = g_mapDrawing.scaleShift;
    draw.origin[0] = g_mapDrawing.pieceX;
    draw.origin[1] = g_mapDrawing.pieceY;
    draw.origin[2] = g_mapDrawing.pieceZ;
    draw.player_depth = g_mapPlayerProjection.depth;
    draw.player_top_x = g_mapPlayerTopScreenX;
    draw.player_top_y = g_mapPlayerTopScreenY;
    draw.player_bottom_x = g_mapPlayerBottomScreenX;
    draw.player_bottom_y = g_mapPlayerBottomScreenY;
    draw.split_distance = g_mapSplitDistance;
    frame.map.push_back(draw);
    frame.map_first = next_packet();
}

void EndFIMapItem(void)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (!frame.map_first || frame.map.empty()) {
        return;
    }
    const MapDraw& draw = frame.map.back();
    if (!frame.fog_levels_read) {
        frame.fog_levels_read = true;
        const auto* levels = reinterpret_cast<const uint8_t*>(g_mapFogLevels);
        for (size_t i = 0; levels && i < frame.fog_levels.size(); ++i) {
            std::memcpy(&frame.fog_levels[i], levels + 4 * i, sizeof(uint16_t));
        }
    }
    // A hook this doesn't know changes the colors its own way, so the game draws that item
    const bool known_hook = !(draw.kind & MAP_DRAW_COLOR_HOOK) || draw.color_hook ||
                            g_mapTileColorAdjust == &DoNothing;
    add_item(frame, (draw.kind & MAP_DRAW_TILE) ? ItemKind::kTile : ItemKind::kPiece, frame.map.size() - 1, nullptr,
             frame.map_first, next_packet(), -1, known_hook);
    frame.map_first = nullptr;
}

}  // extern "C"
