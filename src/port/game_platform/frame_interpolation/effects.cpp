#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

uint8_t effect_kind(const uint32_t* words)
{
    const uint8_t code = uint8_t(words[1] >> 24);
    return (code & kEffectKindBits) == kEffectArcs && code != kEffectArcs ? kEffectScreenArcs : code & kEffectKindBits;
}

EffectState effect_state(const uint32_t* words, uint8_t kind)
{
    EffectState state;
    state.world[0] = float(int16_t(words[2]));
    state.world[1] = float(int16_t(words[2] >> 16));
    state.world[2] = float(int16_t(words[4]));
    if (kind == kEffectSprite) {
        state.size = float(words[6] & 0xFFFF);
        state.angle = float((((int32_t(words[6]) >> 16) + 0x600) & 0xFFF) >> 6);
    } else {
        state.radius[0] = float(words[5] & 0xFFFF);
        state.radius[1] = float(int16_t(words[5] >> 16));
        state.turn = float((words[0] >> 16) & 0xFF);
    }
    return state;
}

EffectState between(const EffectState& a, const EffectState& b, float t)
{
    EffectState state = b;
    for (int i = 0; i < 3; ++i) {
        state.world[i] = a.world[i] + (b.world[i] - a.world[i]) * t;
    }
    state.size = a.size + (b.size - a.size) * t;
    state.angle = around(a.angle, b.angle, t);
    for (int i = 0; i < 2; ++i) {
        state.radius[i] = a.radius[i] + (b.radius[i] - a.radius[i]) * t;
    }
    state.turn = around(a.turn, b.turn, t);
    return state;
}

// Scaled up by the map's scale for arcs and cones
struct EffectPoint {
    int16_t world[3];
    int32_t whole[3];
    float view[3];
};

// Whether the pass draws an item by its point, as CullWorldPrimitive decides (the chip compares pixels without a
// sign).
bool effect_point(const EffectPass& pass, const View& view, const uint32_t* words, const EffectState& state,
                  bool scale_up, int shift, EffectPoint& point)
{
    point.world[0] = int16_t(words[2]);
    point.world[1] = int16_t(words[2] >> 16);
    point.world[2] = int16_t(words[4]);
    if (scale_up) {
        for (int16_t& value : point.world) {
            value = int16_t(value << shift);
        }
    }
    float x, y;
    if (view.exact) {
        gte_point(view, point.world, point.whole);
        uint32_t screen;
        ProjectScreenPoint(point.whole[0], point.whole[1], point.whole[2], pass.camera.h, pass.camera.center_x,
                        pass.camera.center_y, &screen);
        x = float(int16_t(screen));
        y = float(int16_t(screen >> 16));
        for (int i = 0; i < 3; ++i) {
            point.view[i] = float(point.whole[i]);
        }
    } else {
        const float scale = scale_up ? float(1 << shift) : 1.0f;
        const float world[3] = {state.world[0] * scale, state.world[1] * scale, state.world[2] * scale};
        for (int i = 0; i < 3; ++i) {
            const float* row = view.turn + 3 * i;
            point.view[i] = row[0] * world[0] + row[1] * world[1] + row[2] * world[2] + view.place[i];
            point.whole[i] = whole(point.view[i]);
        }
        const ScreenPoint screen = gte_screen(pass.camera, point.view);
        x = screen.x;
        y = screen.y;
    }
    return point.view[2] <= float(pass.point_distance) && point.view[2] >= kNearestDepth && on_screen(x, y);
}

uint32_t screen_word(int x, int y)
{
    return uint32_t(uint16_t(x)) | uint32_t(uint16_t(y)) << 16;
}

// A sprite (0x2C) gets two corners and the middle in front of the camera, and the other two across the middle on the
// screen
void make_effect_sprite(const EffectPass& pass, const View& view, const uint32_t* words, const EffectState& state,
                        int shift, int item, std::vector<Shape>& shapes)
{
    EffectPoint point;
    if (!effect_point(pass, view, words, state, false, shift, point)) {
        return;
    }
    const int angle = (((int32_t(words[6]) >> 16) + 0x600) & 0xFFF) >> 6;
    const int size = int(words[6] & 0xFFFF);
    const int sh = 12 - shift;
    const int across = g_cosTable64[angle] * size >> sh;
    const int down = g_sinTable64[angle] * size >> sh;
    const Camera& camera = pass.camera;
    const int32_t* w = point.whole;
    const int16_t ends[3][3] = {{int16_t(w[0] - across), int16_t(w[1] - down), int16_t(w[2])},
                                {int16_t(w[0] + across), int16_t(down + w[1]), int16_t(w[2])},
                                {int16_t(w[0]), int16_t(w[1]), int16_t(w[2])}};
    int s[3][2];
    for (int i = 0; i < 3; ++i) {
        uint32_t screen;
        ProjectScreenPoint(ends[i][0], ends[i][1], ends[i][2], camera.h, camera.center_x, camera.center_y, &screen);
        s[i][0] = int16_t(screen);
        s[i][1] = int16_t(screen >> 16);
    }
    uint32_t whole[10] = {};
    for (int i = 1; i <= 9; i += 2) {
        whole[i] = words[i];
    }
    whole[2] = screen_word(s[0][0], s[0][1]);
    whole[4] = uint32_t(s[2][1] + s[2][0] - s[0][0]) << 16 | uint16_t(s[2][0] + s[2][1] - s[1][1]);
    whole[6] = uint32_t(s[2][1] + s[2][0] - s[1][0]) << 16 | uint16_t(s[2][0] + s[2][1] - s[0][1]);
    whole[8] = screen_word(s[1][0], s[1][1]);
    Shape& shape = new_shape(shapes, (w[2] >> 2) - 1, item, 9);
    std::copy(whole + 1, whole + 10, shape.packet + 1);
    if (view.exact) {
        return;
    }
    const float* v = point.view;
    const float smooth_across = cosine_at(state.angle) * state.size / float(1 << sh);
    const float smooth_down = sine_at(state.angle) * state.size / float(1 << sh);
    const float first[3] = {v[0] - smooth_across, v[1] - smooth_down, v[2]};
    const float last[3] = {v[0] + smooth_across, v[1] + smooth_down, v[2]};
    const ScreenPoint a = gte_screen(camera, first), b = gte_screen(camera, last), c = gte_screen(camera, v);
    const ScreenPoint corners[4] = {a, {c.x + c.y - b.y, c.y + c.x - a.x}, {c.x + c.y - a.y, c.y + c.x - b.x}, b};
    shape.left_out = int8_t(TrianglesLeftOut(whole + 2, 4, 2));
    shape.floats = true;
    for (int i = 0; i < 4; ++i) {
        shape.x[i] = corners[i].x;
        shape.y[i] = corners[i].y;
        shape.distance[i] = v[2];
    }
}

// Each of the game's pieces is split in 4 along the circle so a ring stays round at any resolution, made last first
// as the game's list draws them.
void add_arc_pieces(const uint32_t* words, bool exact, float x, float y, float r0, float r1, float turn, float depth,
                    int place, int item, std::vector<Shape>& shapes, float brightness = 1)
{
    const int sft = int((words[4] >> 16) & 0xFF);
    auto dimmed = [brightness](uint32_t word) {
        if (brightness >= 1) {
            return word;
        }
        uint32_t out = word & 0xFF000000;
        for (int shift = 0; shift < 24; shift += 8) {
            out |= uint32_t(std::lround(float((word >> shift) & 0xFF) * brightness)) << shift;
        }
        return out;
    };
    const uint32_t outer = dimmed(words[3]);
    const uint32_t color = (outer & (kSeeThrough << 24)) | dimmed(words[1] & 0xFFFFFF) |
                           (kPolygon | kFourCorners | kShaded) << 24;
    const int last = int16_t(int((words[0] >> 8) & 0xFF) - 16) >> sft;
    const int stretch = int32_t(words[0]) >> 24;
    const int tall = 128 + stretch, wide = 128 - stretch;
    int step = (int(words[0] & 0xFF) - 16) >> sft;
    const size_t mode = shapes.size();
    new_shape(shapes, place, item, 1).packet[1] = (outer >> 24 & 0xF0) | game_display::kDrawingMode | kDither;
    if (exact) {
        const int middle_x = int(x), middle_y = int(y), inner = int(r0), outer_radius = int(r1);
        const int whole_turn = int(turn);
        auto at = [&](int n, int radius) {
            const int angle = ((n << sft) + whole_turn) & 0x3F;
            const int sine = g_sinTable64[angle] * tall >> 7;
            const int cosine = g_cosTable64[angle] * wide >> 7;
            return uint32_t(((cosine * radius >> 12) + middle_x) & 0xFFFF) |
                   ((uint32_t(sine * radius) & 0xFFFFF000) + uint32_t(middle_y * 4096)) * 16;
        };
        auto nudged = [](uint32_t corner) { return ((corner + 1) & 0xFFFF) | ((corner & 0xFFFF0000) + 0x10000); };
        uint32_t a = at(step, inner), b = at(step, outer_radius);
        for (++step; step <= last; ++step) {
            const uint32_t before_a = a, before_b = b;
            a = at(step, inner);
            b = at(step, outer_radius);
            const bool same = a == before_a && b == before_b;
            uint32_t* p = new_shape(shapes, place, item, 8).packet;
            p[1] = color;
            p[2] = before_a;
            p[3] = color;
            p[4] = same ? nudged(before_a) : a;
            p[5] = outer;
            p[6] = before_b;
            p[7] = outer;
            p[8] = same ? nudged(before_b) : b;
        }
    } else {
        // A step's corner on each edge, with the angle's cosine and sine found once for both
        auto at = [&](float n, ScreenPoint& on_inner, ScreenPoint& on_outer) {
            const float angle = n * float(1 << sft) + turn;
            const float across = cosine_at(angle) * float(wide), down = sine_at(angle) * float(tall);
            on_inner = {x + across * r0 / (128 * 4096), y + down * r0 / (128 * 4096)};
            on_outer = {x + across * r1 / (128 * 4096), y + down * r1 / (128 * 4096)};
        };
        const int split = g_round_rings ? 4 : 1;
        ScreenPoint a, b;
        at(float(step), a, b);
        for (int n = step * split + 1; n <= last * split; ++n) {
            ScreenPoint next_a, next_b;
            at(float(n) / float(split), next_a, next_b);
            const ScreenPoint corners[4] = {a, next_a, b, next_b};
            a = next_a;
            b = next_b;
            Shape& shape = new_shape(shapes, place, item, 8);
            uint32_t* p = shape.packet;
            p[1] = p[3] = color;
            p[5] = p[7] = outer;
            shape.floats = true;
            for (int i = 0; i < 4; ++i) {
                shape.x[i] = corners[i].x;
                shape.y[i] = corners[i].y;
                shape.distance[i] = depth;
            }
        }
    }
    std::reverse(shapes.begin() + std::ptrdiff_t(mode), shapes.end());
}

// Arcs around a point in the world (0xF0), the lock-on's ring among them
void make_effect_arcs(const EffectPass& pass, const View& view, const uint32_t* words, const EffectState& state,
                      int shift, int item, std::vector<Shape>& shapes)
{
    EffectPoint point;
    if (!effect_point(pass, view, words, state, true, shift, point)) {
        return;
    }
    const Camera& camera = pass.camera;
    const uint32_t flags = words[4] >> 16;
    const int h0 = view.exact ? int(words[5] & 0xFFFF) : int(std::lround(state.radius[0]));
    const int h1 = view.exact ? int(int16_t(words[5] >> 16)) : int(std::lround(state.radius[1]));
    const int place = (flags & 0x100) ? 1 : std::max(1, (point.whole[2] - (std::max(h0, h1) >> 1)) >> 2);
    if (view.exact) {
        const int32_t* w = point.whole;
        const int16_t ends[3][3] = {{int16_t(w[0]), int16_t(w[1] - (h0 << shift)), int16_t(w[2])},
                                    {int16_t(w[0]), int16_t(w[1] - (h1 << shift)), int16_t(w[2])},
                                    {int16_t(w[0]), int16_t(w[1]), int16_t(w[2])}};
        int s[3][2];
        for (int i = 0; i < 3; ++i) {
            uint32_t screen;
            ProjectScreenPoint(ends[i][0], ends[i][1], ends[i][2], camera.h, camera.center_x, camera.center_y, &screen);
            s[i][0] = int16_t(screen);
            s[i][1] = int16_t(screen >> 16);
        }
        const int y = s[2][1];
        int r0 = y - s[0][1], r1 = y - s[1][1];
        // The ring keeps a width, so the edge whose height is larger grows by a pixel (the outer one when equal)
        if (r0 == r1) {
            if (h0 <= h1) {
                ++r1;
            } else {
                ++r0;
            }
        }
        add_arc_pieces(words, true, float(s[2][0]), float(y), float(r0), float(r1), float((words[0] >> 16) & 0xFF),
                       0, place, item, shapes);
        return;
    }
    const float* v = point.view;
    const float scale = float(1 << shift);
    const float ends[2][3] = {{v[0], v[1] - state.radius[0] * scale, v[2]},
                              {v[0], v[1] - state.radius[1] * scale, v[2]}};
    const ScreenPoint middle = gte_screen(camera, v);
    float r0 = middle.y - gte_screen(camera, ends[0]).y, r1 = middle.y - gte_screen(camera, ends[1]).y;
    // If something like a ring is thinner than a pixel it'll be completely hidden so we force it to stay at least one pixel
    if (std::abs(r1 - r0) < 1) {
        if (h0 <= h1) {
            r1 = r0 + 1;
        } else {
            r0 = r1 + 1;
        }
    }
    add_arc_pieces(words, false, middle.x, middle.y, r0, r1, state.turn, v[2], place, item, shapes);
}

// Both in the models' units
Vec3 seen_from(const ViewCamera& from, const ViewCamera& to, Vec3 point)
{
    float turn_from[9], back[9], turn_to[9];
    game_turn(from.turn, turn_from);
    game_turn(to.turn, turn_to);
    if (!invert(turn_from, back)) {
        return point;
    }
    return apply(turn_to, apply(back, point - to_vec(from.models_place))) + to_vec(to.models_place);
}

// Arcs at a place an effect put on the screen (0xF1 to 0xF7). A middle the chip stored is brought back in front of the
// camera the effect used, and the radii keep their size in the world. Arcs the game fixed on the screen go between
// their places there, and others without a stored point stay where their frame put them.
void make_effect_screen_arcs(const GameFrame& frame, const EffectDraw& draw, bool exact, bool moving, int item,
                             std::vector<Shape>& shapes)
{
    const EffectPass& pass = frame.effect_passes[draw.pass];
    const uint32_t* words = frame.effect_words.data() + draw.words;
    const int place = int(words[4] & 0xFFF);
    float x = float(int16_t(words[2])), y = float(int16_t(words[2] >> 16));
    float r0 = float(words[5] & 0xFFFF), r1 = float(int16_t(words[5] >> 16));
    float turn = float((words[0] >> 16) & 0xFF);
    float depth = 0;
    if (!exact) {
        const float h = float(pass.camera.h), center_x = float(pass.camera.center_x);
        const float center_y = float(pass.camera.center_y);
        x = draw.screen[0];
        y = draw.screen[1];
        const EffectDraw* earlier = nullptr;
        const uint32_t* then = nullptr;
        if (moving && draw.before >= 0 && !frame.cut[draw.role]) {
            const GameFrame& before = g_game_frames[g_before];
            earlier = &before.effects[size_t(draw.before)];
            then = before.effect_words.data() + earlier->words;
        }
        const float t = g_progress;
        if (draw.screen[2] <= 0 || h <= 0) {
            if (earlier && game_display::fixed_on_screen(draw.address)) {
                x = earlier->screen[0] + (x - earlier->screen[0]) * t;
                y = earlier->screen[1] + (y - earlier->screen[1]) * t;
                r0 = float(then[5] & 0xFFFF) + (r0 - float(then[5] & 0xFFFF)) * t;
                r1 = float(int16_t(then[5] >> 16)) + (r1 - float(int16_t(then[5] >> 16))) * t;
                turn = around(float((then[0] >> 16) & 0xFF), turn, t);
            }
            depth = float(std::max(place, 1) * 4);
        } else {
            auto in_front = [&](const float* screen) {
                return Vec3{(screen[0] - center_x) * screen[2] / h, (screen[1] - center_y) * screen[2] / h, screen[2]};
            };
            Vec3 middle = in_front(draw.screen);
            float size0 = r0 * middle.z / h, size1 = r1 * middle.z / h;
            if (earlier && earlier->screen[2] > 0) {
                const ViewCamera& from = g_game_frames[g_before].cameras[earlier->role];
                const ViewCamera& to = frame.cameras[draw.role];
                if (from.known && to.known && from.map_scale_shift == to.map_scale_shift) {
                    const Vec3 start = seen_from(from, to, in_front(earlier->screen));
                    const float then0 = float(then[5] & 0xFFFF) * earlier->screen[2] / h;
                    const float then1 = float(int16_t(then[5] >> 16)) * earlier->screen[2] / h;
                    middle = lerp(start, middle, t);
                    size0 = then0 + (size0 - then0) * t;
                    size1 = then1 + (size1 - then1) * t;
                    turn = around(float((then[0] >> 16) & 0xFF), turn, t);
                }
            }
            const FrameCamera& smooth_camera = g_frames[draw.role];
            if (moving && smooth_camera.moves) {
                middle = apply(smooth_camera.shift_turn, middle) + vec(smooth_camera.shift_models);
            }
            if (middle.z < 1) {
                return;
            }
            x = middle.x * h / middle.z + center_x;
            y = middle.y * h / middle.z + center_y;
            r0 = size0 * h / middle.z;
            r1 = size1 * h / middle.z;
            depth = middle.z;
        }
    }
    if (!on_screen(int(std::floor(x)), int(std::floor(y)))) {
        return;
    }
    const bool adds_light = (words[3] >> 24 & kBlendBits) == kAddBlend;
    const float brightness = !exact && moving && draw.fades_in && adds_light ? g_progress : 1;
    add_arc_pieces(words, exact, x, y, r0, r1, turn, depth, place, item, shapes, brightness);
}

// The colors and texture places of a cone's piece that starts at `angle`
void cone_piece_words(const uint32_t* words, int angle, uint32_t inner_color, uint32_t outer_color, uint32_t* p)
{
    const int sft = int(words[4] >> 16) & 0xFF;
    const int texture_shift = int32_t(words[0]) >> 24;
    const int u = int(words[6] & 0xFF);
    const uint32_t inner_v = (words[6] >> 8) & 0xFF, outer_v = (words[7] >> 8) & 0xFF;
    const int mask = (1 << texture_shift) - 1;
    const int width = (int(words[7] & 0xFF) - u) >> texture_shift;
    const int texel = ((angle >> sft) & mask) * (1 + width) + u;
    p[1] = p[7] = outer_color;
    p[3] = uint32_t(int32_t(int16_t(texel))) | (words[6] >> 16) << 16 | outer_v << 8;  // and the palette
    p[4] = p[10] = inner_color;
    p[6] = uint32_t(int32_t(int16_t(texel))) | (words[7] >> 16) << 16 | inner_v << 8;  // and the texture page
    p[9] = uint32_t(int32_t(int16_t(texel + width))) | outer_v << 8;
    p[12] = uint32_t(int32_t(int16_t(texel + width))) | inner_v << 8;
}

// A cone (0xF8), with the chip's whole pixels, facing test and depth average, as the pass draws it
void make_effect_cone(const EffectPass& pass, const View& view, const uint32_t* words, int shift, int item,
                      std::vector<Shape>& shapes)
{
    EffectPoint point;
    if (!effect_point(pass, view, words, EffectState{}, true, shift, point)) {
        return;
    }
    const Camera& camera = pass.camera;
    const int16_t* w = point.world;
    const int32_t shape_word = int32_t(words[0]);
    const int first_height = int((words[0] - 16) & 0x3F);
    const int sft = int(words[4] >> 16) & 0xFF;
    const bool two_sided = (words[4] >> 24) != 0;
    int r0 = int(words[5] & 0xFFFF), r1 = int16_t(words[5] >> 16);
    const int inc = 1 << sft;
    const int first_step = (shape_word >> 16) & 0x3F;
    const int start = inc + first_step;
    const int sh = 12 - shift;
    const int second_height = ((shape_word >> 8) - 16) & 0x3F;
    int16_t inner[3], outer[3];
    inner[1] = int16_t(w[1] + (g_sinTable64[first_height] * r0 >> sh));
    outer[1] = int16_t(w[1] + (g_sinTable64[second_height] * r1 >> sh));
    r0 = g_cosTable64[first_height] * r0 >> 12;
    r1 = g_cosTable64[second_height] * r1 >> 12;
    GteProjector chip(view, camera);
    inner[0] = int16_t((g_cosTable64[first_step] * r0 >> sh) + w[0]);
    inner[2] = int16_t((g_sinTable64[first_step] * r0 >> sh) + w[2]);
    uint32_t inner_screen = chip.project(inner).screen;
    outer[0] = int16_t(w[0] + (g_cosTable64[first_step] * r1 >> sh));
    outer[2] = int16_t(w[2] + (g_sinTable64[first_step] * r1 >> sh));
    uint32_t outer_screen = chip.project(outer).screen;
    const uint32_t inner_color = words[1] & 0xFFFFFF;
    const uint32_t code = (words[3] & (kSeeThrough << 24 | 0xFFFFFF)) |
                          (kPolygon | kFourCorners | kShaded | kTextured) << 24;
    for (int angle = start; angle < start + 64; angle += inc) {
        const int n = angle & 63;
        const uint32_t inner_before = inner_screen, outer_before = outer_screen;
        inner[0] = int16_t(w[0] + (g_cosTable64[n] * r0 >> sh));
        inner[2] = int16_t((g_sinTable64[n] * r0 >> sh) + w[2]);
        inner_screen = chip.project(inner).screen;
        const int facing_a = chip.facing();
        outer[0] = int16_t(w[0] + (g_cosTable64[n] * r1 >> sh));
        outer[2] = int16_t(w[2] + (g_sinTable64[n] * r1 >> sh));
        outer_screen = chip.project(outer).screen;
        const int facing_b = chip.facing();
        if (!two_sided && facing_b <= 0 && facing_a >= 0) {
            continue;
        }
        uint32_t* p = new_shape(shapes, std::max(chip.average_place(), 1), item, 12).packet;
        cone_piece_words(words, angle, inner_color, code, p);
        p[2] = outer_before;
        p[5] = inner_before;
        p[8] = outer_screen;
        p[11] = inner_screen;
    }
}

// The winding of a piece's corners on the screen, as the chip's NCLIP works it out
float winding(const ScreenPoint& a, const ScreenPoint& b, const ScreenPoint& c)
{
    return (b.y - c.y) * a.x + (c.y - a.y) * b.x + (a.y - b.y) * c.x;
}

// A cone from exact corners, its point moved by `carry`
void make_smooth_cone(const EffectPass& pass, const View& view, const uint32_t* from, const uint32_t* colors_from,
                      const uint32_t* words, float t, Vec3 carry, int shift, int item, std::vector<Shape>& shapes)
{
    auto go = [t](float a, float b) { return a + (b - a) * t; };
    EffectState state;
    state.world[0] = go(float(int16_t(from[2])), float(int16_t(words[2]))) + carry.x;
    state.world[1] = go(float(int16_t(from[2] >> 16)), float(int16_t(words[2] >> 16))) + carry.y;
    state.world[2] = go(float(int16_t(from[4])), float(int16_t(words[4]))) + carry.z;
    EffectPoint point;
    if (!effect_point(pass, view, words, state, true, shift, point)) {
        return;
    }
    const Camera& camera = pass.camera;
    auto height = [](uint32_t word) { return float((word - 16) & 0x3F); };
    const float first_height = around(height(from[0]), height(words[0]), t);
    const float second_height = around(height(from[0] >> 8), height(words[0] >> 8), t);
    const float turn = around(float((from[0] >> 16) & 0x3F), float((words[0] >> 16) & 0x3F), t);
    const float r0 = go(float(from[5] & 0xFFFF), float(words[5] & 0xFFFF));
    const float r1 = go(float(int16_t(from[5] >> 16)), float(int16_t(words[5] >> 16)));
    const uint32_t inner_color = color_between(colors_from[1], words[1]);
    const uint32_t outer_color = color_between(colors_from[3], words[3]);
    const int sft = int(words[4] >> 16) & 0xFF;
    const bool two_sided = (words[4] >> 24) != 0;
    const int inc = 1 << sft;
    const float scale = float(1 << shift) / 4096;
    const float inner_y = sine_at(first_height) * r0 * scale, inner_radius = cosine_at(first_height) * r0 / 4096;
    const float outer_y = sine_at(second_height) * r1 * scale, outer_radius = cosine_at(second_height) * r1 / 4096;
    struct Corner {
        ScreenPoint screen;
        float depth;   // nearer than half the projection distance, the chip projects it as if it were there
        float gte_z;  // the chip's distance for the depth average, within 16 bits
    };
    auto corner = [&](float angle, float y, float radius) {
        const float offset[3] = {cosine_at(angle) * radius * scale, y, sine_at(angle) * radius * scale};
        float in_front[3];
        for (int i = 0; i < 3; ++i) {
            const float* row = view.turn + 3 * i;
            in_front[i] = point.view[i] + row[0] * offset[0] + row[1] * offset[1] + row[2] * offset[2];
        }
        return Corner{gte_screen(camera, in_front), std::max(in_front[2], float(camera.h) / 2),
                      std::clamp(in_front[2], 0.0f, 65535.0f)};
    };
    const int whole_turn = int(std::floor(turn));
    const float part = turn - float(whole_turn);
    const int first_step = whole_turn & 0x3F;
    const int start = inc + first_step;
    Corner inner = corner(float(first_step) + part, inner_y, inner_radius);
    Corner outer = corner(float(first_step) + part, outer_y, outer_radius);
    const uint32_t code = (words[3] & (kSeeThrough << 24)) | (kPolygon | kFourCorners | kShaded | kTextured) << 24;
    for (int angle = start; angle < start + 64; angle += inc) {
        const Corner inner_before = inner, outer_before = outer;
        inner = corner(float(angle) + part, inner_y, inner_radius);
        outer = corner(float(angle) + part, outer_y, outer_radius);
        const float facing_a = winding(inner_before.screen, outer_before.screen, inner.screen);
        const float facing_b = winding(outer_before.screen, inner.screen, outer.screen);
        if (!two_sided && facing_b <= 0 && facing_a >= 0) {
            continue;
        }
        const Corner* corners[4] = {&outer_before, &inner_before, &outer, &inner};
        const float sum = inner_before.gte_z + outer_before.gte_z + inner.gte_z + outer.gte_z;
        Shape& shape = new_shape(shapes, std::max(int(sum / 16), 1), item, 12);
        cone_piece_words(words, angle, inner_color, code | outer_color, shape.packet);
        shape.floats = true;
        for (int i = 0; i < 4; ++i) {
            shape.x[i] = corners[i]->screen.x;
            shape.y[i] = corners[i]->screen.y;
            shape.distance[i] = corners[i]->depth;
        }
    }
}

View effect_view(const GameFrame& frame, const EffectPass& pass, bool exact, bool moving)
{
    const FrameCamera& smooth_camera = g_frames[1];
    if (exact || !moving || !smooth_camera.moves || !same_camera(pass.camera, frame.cameras[1])) {
        return gte_view(pass.camera.turn, pass.camera.place, exact);
    }
    View view{};
    std::memcpy(view.turn, smooth_camera.turn, sizeof(view.turn));
    std::memcpy(view.place, smooth_camera.models_place, sizeof(view.place));
    return view;
}

void make_effect(const GameFrame& frame, const EffectDraw& draw, bool exact, bool moving, int item,
                 std::vector<Shape>& shapes)
{
    const EffectPass& pass = frame.effect_passes[draw.pass];
    const uint32_t* words = frame.effect_words.data() + draw.words;
    const uint8_t kind = effect_kind(words);
    if (kind == kEffectScreenArcs) {
        make_effect_screen_arcs(frame, draw, exact, moving, item, shapes);
        return;
    }
    const View view = effect_view(frame, pass, exact, moving);
    const int shift = pass.camera.map_scale_shift;
    EffectState state = effect_state(words, kind);
    const uint32_t* earlier_words = words;
    const uint32_t* earlier_colors = words;
    bool goes_between = false;
    Vec3 carry{0, 0, 0};
    if (!exact && moving && draw.before >= 0) {
        const GameFrame& before = g_game_frames[g_before];
        const EffectDraw& earlier = before.effects[size_t(draw.before)];
        earlier_words = before.effect_words.data() + earlier.words;
        earlier_colors = draw.colors_jumped ? words : earlier_words;
        const float size = state.size;
        goes_between = true;
        state = between(effect_state(earlier_words, kind), state, g_progress);
        if (draw.size_jumped) {
            state.size = size;
        }
    } else if (!exact && moving && draw.carried && draw.turn >= 0 && frame.turns[size_t(draw.turn)].paired) {
        // A sprite's point is scaled up by the map's scale already, its object's place isn't
        const float scale = kind == kEffectSprite ? float(1 << shift) : 1.0f;
        carry = vec(frame.turns[size_t(draw.turn)].came) * (scale * (1 - g_progress));
        state.world[0] += carry.x;
        state.world[1] += carry.y;
        state.world[2] += carry.z;
    }
    switch (kind) {
    case kEffectSprite:
        make_effect_sprite(pass, view, words, state, shift, item, shapes);
        break;
    case kEffectArcs: {
        uint32_t arcs[6];
        std::copy_n(words, 6, arcs);
        arcs[1] = (words[1] & 0xFF000000) | color_between(earlier_colors[1], words[1]);
        arcs[3] = (words[3] & 0xFF000000) | color_between(earlier_colors[3], words[3]);
        make_effect_arcs(pass, view, arcs, state, shift, item, shapes);
        break;
    }
    case kEffectCone:
        if (view.exact) {
            make_effect_cone(pass, view, words, shift, item, shapes);
        } else {
            make_smooth_cone(pass, view, earlier_words, earlier_colors, words, goes_between ? g_progress : 1, carry,
                             shift, item, shapes);
        }
        break;
    default:
        break;
    }
}

// The lock-on's 4 arrows (DrawLockOnReticle), made last first as the game's list draws them
void make_lock_on(const GameFrame& frame, const LockOnDraw& draw, bool exact, bool moving, int item,
                  std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    const int sh = 12 - camera.map_scale_shift;
    // The target's point in front of the camera, in the game's whole numbers or in floats
    int32_t whole_middle[3];
    float middle[3];
    if (exact) {
        const View view = gte_view(camera.turn, camera.place, true);
        gte_point(view, draw.point, whole_middle);
        if (whole_middle[2] > draw.point_distance || whole_middle[2] < kNearestDepth) {
            return;
        }
        uint32_t screen;
        if (int32_t(ProjectScreenPoint(whole_middle[0], whole_middle[1], whole_middle[2], camera.h, camera.center_x,
                                       camera.center_y, &screen)) < 0 || !on_screen(screen)) {
            return;
        }
    } else {
        const FrameCamera& smooth_camera = g_frames[1];
        float turn[9], place[3];
        if (moving && smooth_camera.moves && same_camera(camera, frame.cameras[1])) {
            std::memcpy(turn, smooth_camera.turn, sizeof(turn));
            std::memcpy(place, smooth_camera.models_place, sizeof(place));
        } else {
            game_turn(camera.turn, turn);
            store(to_vec(camera.place), place);
        }
        float world[3] = {float(draw.point[0]), float(draw.point[1]), float(draw.point[2])};
        if (moving && frame.lock_ons.size() == 1 && g_game_frames[g_before].lock_ons.size() == 1) {
            const LockOnDraw& before = g_game_frames[g_before].lock_ons[0];
            // The game starts the timer again for another target, so the arrows fly in anew
            if (before.target == draw.target && draw.timer <= before.timer) {
                const Vec3 from{float(before.point[0]), float(before.point[1]), float(before.point[2])};
                store(from + (vec(world) - from) * g_progress, world);
            }
        }
        store(apply(turn, vec(world)) + vec(place), middle);
        const ScreenPoint at = gte_screen(camera, middle);
        if (middle[2] > float(draw.point_distance) || middle[2] < kNearestDepth || !on_screen(at.x, at.y)) {
            return;
        }
    }
    auto table = [](int angle, bool cosine) { return int(rcossin_tbl[2 * (angle & 0xFFF) + (cosine ? 1 : 0)]); };
    const size_t first_shape = shapes.size();
    for (int k = 0; k < 4; ++k) {
        new_shape(shapes, 1, item, 1).packet[1] = draw.mode;
        const int a = k << 10;
        const int angles[4] = {a - 112, a, a, a + 112};
        const int radii[4] = {draw.outer, draw.inner, draw.outer, draw.outer};
        Shape& shape = new_shape(shapes, 1, item, 8);
        shape.floats = !exact;
        for (int i = 0; i < 4; ++i) {
            const int across = table(angles[i], true) * radii[i], down = table(angles[i], false) * radii[i];
            shape.packet[1 + 2 * i] = draw.color;
            if (exact) {
                const int16_t x = int16_t((across >> sh) + whole_middle[0]);
                const int16_t y = int16_t((down >> sh) + whole_middle[1]);
                ProjectScreenPoint(x, y, int16_t(whole_middle[2]), camera.h, camera.center_x, camera.center_y,
                                   &shape.packet[2 + 2 * i]);
            } else {
                const float corner[3] = {float(across) / float(1 << sh) + middle[0],
                                         float(down) / float(1 << sh) + middle[1], middle[2]};
                const ScreenPoint screen = gte_screen(camera, corner);
                shape.x[i] = screen.x;
                shape.y[i] = screen.y;
                shape.distance[i] = middle[2];
            }
        }
        shape.packet[1] |= (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
    }
    std::reverse(shapes.begin() + std::ptrdiff_t(first_shape), shapes.end());
}

void match_effects(GameFrame& now, const GameFrame& before)
{
    auto collect = [](const GameFrame& frame, std::vector<KeyedItem>& list) {
        list.clear();
        for (size_t i = 0; i < frame.effects.size(); ++i) {
            const EffectDraw& draw = frame.effects[i];
            if (draw.owner) {
                const uint8_t kind = effect_kind(frame.effect_words.data() + draw.words);
                list.push_back({{draw.owner, draw.generation, kind}, int(i)});
            }
        }
    };
    static std::vector<KeyedItem> earlier, later;
    collect(before, earlier);
    collect(now, later);
    each_key(earlier, later, [&now, &before](std::span<const KeyedItem> items, std::span<const KeyedItem> found) {
        for (const KeyedItem& i : items) {
            now.effects[size_t(i.item)].count = int(items.size());
            now.effects[size_t(i.item)].count_before = int(found.size());
        }
        // An object that keeps its items in places of its own reuses a place for a new one, so they pair by place
        static std::vector<int> by_place;
        by_place.clear();
        for (const KeyedItem& j : found) {
            const int place = before.effects[size_t(j.item)].kept_place;
            if (place >= 0) {
                by_place.resize(std::max(by_place.size(), size_t(place) + 1), -1);
                by_place[size_t(place)] = j.item;
            }
        }
        for (const KeyedItem& i : items) {
            EffectDraw& draw = now.effects[size_t(i.item)];
            if (draw.kept_place >= 0 && !draw.starts && size_t(draw.kept_place) < by_place.size()) {
                draw.before = by_place[size_t(draw.kept_place)];
            }
        }
        // The rest, except those made anew each frame, pair in order when both frames have as many
        auto others = [](const GameFrame& frame, std::span<const KeyedItem> list, std::vector<int>& out) {
            out.clear();
            for (const KeyedItem& i : list) {
                const EffectDraw& draw = frame.effects[size_t(i.item)];
                if (draw.kept_place < 0 && !draw.carried) {
                    out.push_back(i.item);
                }
            }
        };
        static std::vector<int> then_others, now_others;
        others(before, found, then_others);
        others(now, items, now_others);
        if (then_others.size() == now_others.size()) {
            for (size_t n = 0; n < now_others.size(); ++n) {
                now.effects[size_t(now_others[n])].before = then_others[n];
            }
        }
    });
}

// A beam makes its flash where it hits a wall anew each frame (FINewestFlash), so the newest goes from the frame
// before's newest and the one left behind comes up from nothing
void match_newest(GameFrame& now, const GameFrame& before)
{
    auto items_of = [](const GameFrame& frame, const GameFrame::NewestFlash& flash) {
        std::vector<size_t> items;
        for (size_t i = 0; i < frame.effects.size(); ++i) {
            if (frame.effects[i].owner == flash.flash && frame.effects[i].generation == flash.generation) {
                items.push_back(i);
            }
        }
        return items;
    };
    for (const GameFrame::NewestFlash& flash : now.newest_flashes) {
        const auto left = std::find_if(before.newest_flashes.begin(), before.newest_flashes.end(),
                                       [&flash](const GameFrame::NewestFlash& then) {
                                           return then.beam == flash.beam;
                                       });
        if (left == before.newest_flashes.end()) {
            continue;
        }
        const std::vector<size_t> items = items_of(now, flash), earlier_items = items_of(before, *left);
        bool alike = items.size() == earlier_items.size();
        for (size_t n = 0; alike && n < items.size(); ++n) {
            alike = effect_kind(now.effect_words.data() + now.effects[items[n]].words) ==
                    effect_kind(before.effect_words.data() + before.effects[earlier_items[n]].words);
        }
        if (!alike) {
            continue;
        }
        for (size_t n = 0; n < items.size(); ++n) {
            now.effects[items[n]].before = int(earlier_items[n]);
        }
        for (const size_t i : items_of(now, *left)) {
            now.effects[i].before = -1;
            now.effects[i].fades_in = true;
        }
    }
}

// A sprite's packet is its item, arcs begin with their item (the drawing mode), and a cone's are its pieces. An item
// the pass didn't draw keeps the words it was queued with.
void effect_packets(const GameFrame& frame, const EffectDraw& draw, std::vector<const uint32_t*>& packets)
{
    const uint32_t* copy = frame.effect_words.data() + draw.words;
    const uint8_t kind = effect_kind(copy);
    if ((kind == kEffectSprite || kind == kEffectArcs || kind == kEffectScreenArcs) &&
        (draw.address[0] != copy[0] || draw.address[1] != copy[1] || draw.address[2] != copy[2])) {
        packets.push_back(draw.address);
    }
    const auto* end = reinterpret_cast<const uint32_t*>(draw.end);
    for (const auto* packet = reinterpret_cast<const uint32_t*>(draw.first); packet < end;
         packet += packet_length(packet) + 1) {
        packets.push_back(packet);
    }
}

size_t effect_item_words(uint8_t kind)
{
    return kind == kEffectSprite ? 10 : kind == kEffectCone ? 8 : 6;
}

void end_effect(GameFrame& frame, const void* packets)
{
    if (!frame.effect_open) {
        return;
    }
    frame.effect_open = false;
    EffectDraw& draw = frame.effects.back();
    draw.end = std::max(draw.first, static_cast<const uint8_t*>(packets));
    add_item(frame, ItemKind::kEffect, frame.effects.size() - 1, nullptr, draw.first, draw.end, -1,
             true);
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIEffectPass(const void* queue, const void* end)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    const auto* first = static_cast<const uint32_t*>(queue);
    const auto* last = static_cast<const uint32_t*>(end);
    frame.effect_queue = first;
    frame.effect_copy = frame.effect_words.size();
    if (last > first) {
        frame.effect_words.insert(frame.effect_words.end(), first, last);
    }
    EffectPass pass{};
    pass.camera = current_camera();
    pass.point_distance = int(g_pointDrawDistance) * 4;
    frame.effect_passes.push_back(pass);
}

void AddFIEffectItem(const void* item, const void* packets)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    end_effect(frame, packets);
    const auto* words = static_cast<const uint32_t*>(item);
    const uint8_t kind = effect_kind(words);
    if (frame.effect_passes.empty() ||
        (kind != kEffectSprite && kind != kEffectArcs && kind != kEffectScreenArcs && kind != kEffectCone)) {
        return;
    }
    const auto* first = static_cast<const uint8_t*>(packets);
    EffectDraw draw{frame.effect_passes.size() - 1, words, frame.effect_copy + size_t(words - frame.effect_queue),
                    first, first};
    if (const ObjectTurn* turn = turn_of(frame, static_cast<const uint8_t*>(item))) {
        draw.owner = turn->owner;
        draw.generation = turn->generation;
        draw.turn = int(turn - frame.turns.data());
    }
    for (const GameFrame::EffectPlace& kept : frame.effect_places) {
        if (kept.item == item) {
            draw.kept_place = kept.place;
            draw.starts = kept.starts;
            break;
        }
    }
    auto marked = [item](const std::vector<const void*>& items) {
        return std::find(items.begin(), items.end(), item) != items.end();
    };
    draw.colors_jumped = marked(frame.colors_jumped);
    draw.size_jumped = marked(frame.sizes_jumped);
    draw.carried = std::any_of(frame.carried_items.begin(), frame.carried_items.end(),
                               [item](const auto& run) { return item >= run.first && item < run.second; });
    if (kind == kEffectScreenArcs) {
        // The camera is from before the game's update when the arcs were queued before it
        draw.role = frame.camera_updated && static_cast<const uint8_t*>(item) < frame.effect_update_mark ? 0 : 1;
        draw.screen[0] = float(int16_t(words[2]));
        draw.screen[1] = float(int16_t(words[2] >> 16));
        float x, y, distance;
        if (StoredScreenPoint(&words[2], words[2], &x, &y, &distance) && distance > 0) {
            draw.screen[0] = x;
            draw.screen[1] = y;
            draw.screen[2] = distance;
        }
    }
    frame.effects.push_back(draw);
    frame.effect_open = true;
}

void EndFIEffectPass(const void* packets)
{
    using namespace frame_interpolation;
    end_effect(g_game_frames[g_building], packets);
}

void FIEffectPlace(const void* item, int index, int starts)
{
    using namespace frame_interpolation;
    g_game_frames[g_building].effect_places.push_back({item, index, starts != 0});
}

void FIEffectPlacePair(const void* item, int words, int place, int starts)
{
    FIEffectPlace(item, place, starts);
    FIEffectPlace(static_cast<const uint32_t*>(item) + words, place + 1, starts);
}

void FIEffectsCarried(const void* first, const void* end)
{
    using namespace frame_interpolation;
    g_game_frames[g_building].carried_items.push_back({first, end});
}

void FIEffectSizeJumped(const void* item, int jumped)
{
    if (jumped) {
        using namespace frame_interpolation;
        g_game_frames[g_building].sizes_jumped.push_back(item);
    }
}

void FINewestFlash(const void* beam, const void* flash)
{
    using namespace frame_interpolation;
    g_game_frames[g_building].newest_flashes.push_back({beam, flash, generation_of(flash)});
}

void FIEffectColorsJumped(const void* item, int jumped)
{
    if (jumped) {
        using namespace frame_interpolation;
        g_game_frames[g_building].colors_jumped.push_back(item);
    }
}

void FILockOnArrows(const void* point, int innerRadius, int outerRadius, unsigned mode, unsigned color,
                    const void* packets)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    LockOnDraw draw{};
    std::memcpy(draw.point, point, sizeof(draw.point));
    draw.inner = innerRadius;
    draw.outer = outerRadius;
    draw.mode = mode;
    draw.color = color;
    draw.camera = current_camera();
    draw.point_distance = int(g_pointDrawDistance) * 4;
    draw.target = g_player.lockOnIndex;
    draw.timer = g_player.lockOnSoundTimer;
    frame.lock_ons.push_back(draw);
    // 4 arrows, each a drawing mode (2 words) and a shaded four-cornered shape (9 words)
    const auto* first = static_cast<const uint8_t*>(packets);
    add_item(frame, ItemKind::kLockOn, frame.lock_ons.size() - 1, nullptr, first, first + 4 * 11 * 4,
             -1, true);
}

}  // extern "C"
