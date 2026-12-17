#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

namespace {

// Its place in the game's units, before the map's scale; its turn in 4096ths
struct ShadowState {
    float place[3];
    float turn;
    float radius;
    float height;
};

// The packet's words other than its corners, the color (fainter the higher its caster is above the ground) and each
// corner's texture place. The top bit of the size picks the second of two images side by side.
void shadow_words(const ShadowDraw& draw, int height, uint32_t* p)
{
    const uint32_t brightness = height < 64 ? 128 : uint32_t(576 - height) >> 2;
    const uint32_t u = draw.size > 0 ? 32 : 64;
    p[1] = (kPolygon | kFourCorners | kTextured | kSeeThrough) << 24 | brightness << 16 | brightness << 8 | brightness;
    p[3] = 0x7C50u << 16 | 0x20u << 8 | u;
    p[5] = 0x004Fu << 16 | 0x20u << 8 | (u + 31);
    p[7] = uint32_t(draw.spare[0]) << 16 | 0x3Fu << 8 | u;
    p[9] = uint32_t(draw.spare[1]) << 16 | 0x3Fu << 8 | (u + 31);
}

// DrawShadows draws no shadow whose caster is more than 576 above it, and its color is (576 - height) / 4, at most 128
constexpr float kFarthestBelow = 576;
constexpr float kUnitsAStep = 4;

// Where a shadow lies in front of the camera
struct PlacedShadow {
    std::array<Vec3, 4> corners;
    Vec3 unit_down;  // one of the game's units of height, straight down
    float height;    // how far its caster is above it
    float radius;
    bool made = false;
};

// Each shadow in the frame being made, by its place in the game frame's shadows
std::vector<PlacedShadow> g_made_shadows;

void place_upright(PlacedShadow& placed, const float* camera_turn, int map_scale_shift, float height, float radius)
{
    placed.unit_down = Vec3{camera_turn[1], camera_turn[4], camera_turn[7]} * float(1 << map_scale_shift);
    placed.height = height;
    placed.radius = radius;
}

// Where DrawShadows puts it in front of the camera
void place_exactly(const ShadowDraw& draw, int32_t in_front[4][3], PlacedShadow& placed)
{
    const int scale = draw.camera.map_scale_shift;
    const int middle[3] = {draw.place[0] << scale, draw.place[1] << scale, draw.place[2] << scale};
    const int radius = draw.size & 0x7FFF;
    const int stretch = int((uint32_t(int32_t(draw.turn)) >> 6) & 0x3C0);
    const int turn = draw.turn & 0xFFF;
    const int shift = 12 - scale;
    int16_t corners[4][3];
    for (int i = 0; i < 2; ++i) {
        const int at = ((i == 0 ? turn - stretch : turn + stretch) & 0xFFF) * 2;
        corners[i][0] = int16_t((rcossin_tbl[at] * radius >> shift) + middle[0]);
        corners[i][1] = int16_t(middle[1]);
        corners[i][2] = int16_t((rcossin_tbl[at + 1] * radius >> shift) + middle[2]);
    }
    for (int k = 0; k < 3; ++k) {
        corners[2][k] = int16_t(2 * middle[k] - corners[1][k]);
        corners[3][k] = int16_t(2 * middle[k] - corners[0][k]);
    }
    const View view = gte_view(draw.camera.turn, draw.camera.place, true);
    for (int i = 0; i < 4; ++i) {
        gte_point(view, corners[i], in_front[i]);
        placed.corners[size_t(i)] = {float(in_front[i][0]), float(in_front[i][1]), float(in_front[i][2])};
    }
    place_upright(placed, view.turn, scale, float(draw.height), float(radius));
}

// As DrawShadows draws it
void make_shadow_exact(const ShadowDraw& draw, int item, PlacedShadow& made, std::vector<Shape>& shapes)
{
    int32_t in_front[4][3];
    place_exactly(draw, in_front, made);
    GteLastPoints chip;
    uint32_t screen[4];
    for (int i = 0; i < 4; ++i) {
        chip.push(gte_project(draw.camera, in_front[i]));
        screen[i] = chip.points[2].screen;
    }
    uint32_t* p = new_shape(shapes, std::max(chip.average_place(), 1), item, 9).packet;
    shadow_words(draw, draw.height, p);
    for (int i = 0; i < 4; ++i) {
        p[2 + 2 * i] = screen[i];
    }
}

void make_shadow_smooth(const ShadowDraw& draw, const ShadowState& state, const float* camera_turn,
                        const float* camera_place, int item, PlacedShadow& made, std::vector<Shape>& shapes)
{
    const float scale = float(1 << draw.camera.map_scale_shift);
    const Vec3 middle{state.place[0] * scale, state.place[1] * scale, state.place[2] * scale};
    const float size = state.radius * scale / 4096.0f;
    const float stretch = float((uint32_t(int32_t(draw.turn)) >> 6) & 0x3C0);
    Vec3 corners[4];
    for (int i = 0; i < 2; ++i) {
        const float at = i == 0 ? state.turn - stretch : state.turn + stretch;
        corners[i] = {middle.x + table_at(at, 0) * size, middle.y, middle.z + table_at(at, 1) * size};
    }
    corners[2] = middle * 2 - corners[1];
    corners[3] = middle * 2 - corners[0];
    Shape& shape = new_shape(shapes, 0, item, 9);
    shadow_words(draw, int(std::lround(state.height)), shape.packet);
    shape.floats = true;
    float depth_sum = 0;
    for (int i = 0; i < 4; ++i) {
        const Vec3 in_front = apply(camera_turn, corners[i]) + vec(camera_place);
        made.corners[size_t(i)] = in_front;
        float depth = 0;
        const ScreenPoint at = perspective({in_front.x, in_front.y, in_front.z}, draw.camera, depth, g_chipCorners != 0);
        depth_sum += depth;
        shape.x[i] = at.x;
        shape.y[i] = at.y;
        shape.distance[i] = depth;
    }
    shape.place = std::clamp(int(std::floor(depth_sum)) >> 4, 1, SceneDepths() - 1);
    place_upright(made, camera_turn, draw.camera.map_scale_shift, state.height, state.radius);
}

// The box a shadow falls through, from its radius above its caster's feet, so that ground rising under it takes it
// too, down to where DrawShadows stops drawing it. False for one that has no size.
bool column_of(const ShadowDraw& shadow, const PlacedShadow& placed, renderer::Surface& surface)
{
    const std::array<Vec3, 4>& corners = placed.corners;
    const Vec3 across = corners[1] - corners[0], down = corners[2] - corners[0];
    if (shadow.camera.h <= 0 || placed.radius <= 0 || length(cross(across, down)) == 0) {
        return false;
    }
    const Vec3 top = corners[0] - placed.unit_down * (placed.height + placed.radius);
    const Vec3 reach = placed.unit_down * (placed.radius + kFarthestBelow);
    const float h = float(shadow.camera.h);
    auto put = [h](Vec3 point, float* out) {
        out[0] = point.x * h;
        out[1] = point.y * h;
        out[2] = point.z;
    };
    surface.middle[0] = float(shadow.camera.center_x);
    surface.middle[1] = float(shadow.camera.center_y);
    put(top, surface.corner);
    put(across, surface.across);
    put(down, surface.down);
    put(reach, surface.reach);
    surface.lengths[0] = length(across) / length(reach);
    surface.lengths[1] = length(down) / length(reach);
    surface.above = placed.radius;
    surface.below = kFarthestBelow;
    surface.step = kUnitsAStep;
    surface.caster = 0;
    return true;
}

}  // namespace

void make_shadow_item(const GameFrame& frame, const ShadowDraw& draw, bool exact, bool moving, int item,
                      std::vector<Shape>& shapes)
{
    // With the game's own arithmetic, the PS1's look, it stays skipped
    if (exact && draw.too_high) {
        return;
    }
    PlacedShadow& made = g_made_shadows[size_t(&draw - frame.shadows.data())];
    made.made = true;
    if (exact) {
        make_shadow_exact(draw, item, made, shapes);
        return;
    }
    ShadowState state{{float(draw.place[0]), float(draw.place[1]), float(draw.place[2])},
                      float(draw.turn & 0xFFF),
                      float(draw.size & 0x7FFF),
                      float(draw.height)};
    float camera_turn[9], camera_place[3];
    frame_camera_of(frame, draw.camera, draw.first, moving, camera_turn, camera_place);
    if (moving) {
        if (draw.frames_back > 0 && !frame.cut[1]) {
            const ShadowPose& earlier = draw.earlier;
            if (earlier.map_scale_shift == draw.map_scale_shift && (earlier.size > 0) == (draw.size > 0)) {
                // One drawn further back goes on at its own pace, as its caster's model does
                const float along = (float(draw.frames_back - 1) + g_progress) / float(draw.frames_back);
                for (int k = 0; k < 3; ++k) {
                    state.place[k] = float(earlier.place[k]) + float(draw.place[k] - earlier.place[k]) * along;
                }
                state.turn = around(float(earlier.turn & 0xFFF) / 64, state.turn / 64, along) * 64;
                const float radius = float(earlier.size & 0x7FFF);
                state.radius = radius + (state.radius - radius) * along;
                state.height = float(earlier.height) + (state.height - float(earlier.height)) * along;
            }
        }
    }
    make_shadow_smooth(draw, state, camera_turn, camera_place, item, made, shapes);
}

void start_made_shadows(size_t shadows)
{
    g_made_shadows.assign(shadows, PlacedShadow{});
}

namespace {

// Each caster's last shadows, kept while the object stays the same, so one that goes undrawn comes back from where it
// was
struct KeptShadow {
    const void* owner;
    uint32_t generation;
    int count;
    uint32_t frame;
    ShadowPose pose;
};

std::vector<KeptShadow> g_kept_shadows;
uint32_t g_shadow_frame = 0;

}  // namespace

// A shadow pairs with the last one the same caster cast as many shadows before. `before` is the frame before.
void match_shadows(GameFrame& now, const GameFrame& before)
{
    ++g_shadow_frame;
    for (ShadowDraw& draw : now.shadows) {
        for (size_t i = 0; draw.owner && i < before.shadows.size(); ++i) {
            const ShadowDraw& then = before.shadows[i];
            if (then.owner == draw.owner && then.generation == draw.generation && then.count == draw.count) {
                draw.before = int(i);
                break;
            }
        }
        if (!draw.owner) {
            continue;
        }
        const auto same = [&draw](const KeptShadow& kept) {
            return kept.owner == draw.owner && kept.count == draw.count;
        };
        auto kept = std::find_if(g_kept_shadows.begin(), g_kept_shadows.end(), same);
        if (kept == g_kept_shadows.end()) {
            kept = g_kept_shadows.insert(kept, KeptShadow{draw.owner, draw.generation, draw.count, 0, {}});
        } else if (kept->generation == draw.generation) {
            draw.earlier = kept->pose;
            draw.frames_back = int(g_shadow_frame - kept->frame);
        }
        kept->generation = draw.generation;
        kept->frame = g_shadow_frame;
        kept->pose = draw;
    }
    std::erase_if(g_kept_shadows, [](const KeptShadow& kept) { return generation_of(kept.owner) != kept.generation; });
}

void shift_kept_shadows(const int32_t* by)
{
    for (KeptShadow& kept : g_kept_shadows) {
        for (int i = 0; i < 3; ++i) {
            kept.pose.place[i] = int16_t(kept.pose.place[i] + by[i]);
        }
    }
}

void note_shadow(const void* packet, const void* queued, const void* caster)
{
    GameFrame& frame = g_game_frames[g_building];
    int count = 0;
    for (const ShadowDraw& earlier : frame.shadows) {
        count += earlier.owner == caster ? 1 : 0;
    }
    ShadowDraw& draw = frame.shadows.emplace_back();
    draw.camera = current_camera();
    draw.map_scale_shift = draw.camera.map_scale_shift;
    draw.first = static_cast<const uint8_t*>(packet);
    draw.end = packet ? draw.first + 10 * sizeof(uint32_t) : nullptr;
    draw.too_high = packet == nullptr;
    draw.owner = caster;
    draw.generation = generation_of(caster);
    const auto* queue = static_cast<const int16_t*>(queued);
    draw.size = queue[0];
    draw.height = queue[1];
    std::copy_n(queue + 2, 3, draw.place);
    draw.turn = queue[5];
    draw.count = count;
    if (draw.too_high) {
        // It lies at its caster's feet, as one does whose caster stands on something
        draw.place[1] = int16_t(draw.place[1] - draw.height);
        draw.height = 0;
    } else {
        const auto* words = static_cast<const uint32_t*>(packet);
        draw.spare[0] = uint16_t(words[7] >> 16);
        draw.spare[1] = uint16_t(words[9] >> 16);
    }
    add_item(frame, ItemKind::kShadow, frame.shadows.size() - 1, nullptr, draw.first, draw.end, -1, true);
}

static const ShadowDraw* drawn_shadow(int item)
{
    const GameFrame& frame = g_game_frames[g_drawn];
    if (item < 0 || size_t(item) >= frame.items.size() || frame.items[size_t(item)].kind != ItemKind::kShadow) {
        return nullptr;
    }
    return &frame.shadows[frame.list_indexes[size_t(item)]];
}

const void* shadow_caster(int item)
{
    const ShadowDraw* const shadow = drawn_shadow(item);
    return shadow ? shadow->owner : nullptr;
}

bool shadow_too_high(int item)
{
    const ShadowDraw* const shadow = drawn_shadow(item);
    return shadow && shadow->too_high;
}

void shadow_columns(std::vector<renderer::Surface>& columns, std::vector<const void*>& casters)
{
    const GameFrame& frame = g_game_frames[g_drawn];
    columns.assign(frame.shadows.size(), renderer::Surface{});
    casters.assign(frame.shadows.size(), nullptr);
    for (size_t i = 0; i < frame.shadows.size(); ++i) {
        const ShadowDraw& shadow = frame.shadows[i];
        PlacedShadow placed;
        if (i < g_made_shadows.size() && g_made_shadows[i].made) {
            placed = g_made_shadows[i];
        } else {
            int32_t in_front[4][3];
            place_exactly(shadow, in_front, placed);
        }
        if (column_of(shadow, placed, columns[i])) {
            casters[i] = shadow.owner;
        }
    }
}

int shadow_column(int item, bool made)
{
    const ShadowDraw* const shadow = drawn_shadow(item);
    if (!shadow) {
        return -1;
    }
    const size_t column = size_t(shadow - g_game_frames[g_drawn].shadows.data());
    return (column < g_made_shadows.size() && g_made_shadows[column].made) == made ? int(column) : -1;
}

}  // namespace frame_interpolation
