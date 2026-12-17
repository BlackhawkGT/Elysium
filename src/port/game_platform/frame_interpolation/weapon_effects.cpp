#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

// The Shining Laser's beam (DrawShiningLaserBeamGeometry), each piece going into the 3D ordering table by its last
// corner's distance, the tube's 32 places nearer
void make_laser_beam(const LaserBeamDraw& draw, const View& view, const int16_t* place, const int16_t* turn,
                     float counter, float rings, bool exact, int item, std::vector<Shape>& shapes)
{
    const View beam_view = turned_in_view(view, turn, place);
    GteProjector chip(beam_view, draw.camera);
    // A point `length` along an angle of 64 a turn, rounded as the game does, on the straight line between the
    // table's points for angles between them
    auto along = [](const int16_t* table, float angle, int length) {
        const float whole = std::floor(angle);
        const int at = int(whole) & 63;
        const float value = float(table[at]) + float(table[(at + 1) & 63] - table[at]) * (angle - whole);
        return int16_t(uint32_t(int32_t(std::floor(value * float(length)))) >> 12);
    };
    const int16_t* const cosine = g_cosTable64;
    const int16_t* const sine = g_sinTable64;
    const float phase = std::fmod(counter, 8.0f);
    const float scroll = std::fmod(counter, 16.0f);
    const bool in_between = counter != std::floor(counter) || rings != std::floor(rings);
    const int radius = draw.level * 4 + 16;
    uint32_t words[12];
    int16_t a[4] = {}, b[4] = {};
    for (int ring = 0; ring < int(std::ceil(rings)); ++ring) {
        const float part = std::min(rings - float(ring), 1.0f);
        b[2] = int16_t(std::lround(-(float(ring) + part) * 256));
        b[0] = along(cosine, phase + 56, radius);
        b[1] = along(sine, phase + 56, radius);
        a[0] = ring ? b[0] : 0;
        a[1] = ring ? b[1] : 0;
        GtePoint near_corner = chip.project(a);
        // The ring's 32 rows of the texture, 32 further each ring and 8 back each game frame, kept inside its 128 rows
        // since the image repeats every 32
        float texture_v = float(ring * 32) - 8 * scroll;
        texture_v -= 128 * std::floor(texture_v / 128);
        if (texture_v >= 96) {
            texture_v -= 96;
        }
        const uint32_t v = uint32_t(texture_v), v1 = v + 31;
        GtePoint far_corner = chip.project(b);
        for (int side = 0; side < 8; ++side) {
            b[0] = along(cosine, phase + float(side * 8), radius);
            b[1] = along(sine, phase + float(side * 8), radius);
            a[0] = ring ? b[0] : 0;
            a[1] = ring ? b[1] : 0;
            const GtePoint near_before = near_corner, far_before = far_corner;
            near_corner = chip.project(a);
            far_corner = chip.project(b);
            words[1] = near_before.screen;
            words[4] = far_before.screen;
            words[0] = words[3] = 0x3E808080;
            words[2] = v << 8 | 0x7D5100E0;
            words[5] = v1 << 8 | 0x2E00E0;
            words[6] = words[9] = COLOR_NEUTRAL;
            words[7] = near_corner.screen;
            words[8] = v << 8 | 0xEF;
            words[10] = far_corner.screen;
            words[11] = v1 << 8 | 0xEF;
            if (chip.facing() < 0) {
                continue;
            }
            Shape& shape = new_shape(shapes, std::max((chip.depths[3] >> 2) - 32, 0), item, 12);
            std::copy_n(words, 12, shape.packet + 1);
            float_corners(shape, exact, std::array{near_before, far_before, near_corner, far_corner});
            if (in_between) {
                const float far_v = texture_v + 31 * part;
                const TextureCoordinates places[4] = {{0xE0, texture_v}, {0xE0, far_v}, {0xEF, texture_v},
                                                      {0xEF, far_v}};
                std::copy_n(places, 4, shape.texture);
                shape.exact_texture = true;
            }
        }
        a[2] = b[2];
    }
    // Between frames a band comes out of the laser's place before it reaches the first ring
    float first = std::fmod(counter, 4.0f);
    if (first > 3) {
        first -= 4;
    }
    for (float ring = first; ring < rings; ring += 4) {
        a[0] = along(cosine, phase + 56, radius);
        a[1] = along(sine, phase + 56, radius);
        a[2] = int16_t(std::lround((-1 - ring) * 256));
        GtePoint inner = chip.project(a);
        b[0] = along(cosine, phase - 4, radius + 64);
        b[1] = along(sine, phase - 4, radius + 64);
        b[2] = int16_t(std::lround(-384 - ring * 256));
        GtePoint outer = chip.project(b);
        for (int n = 0; n < 64; n += 8) {
            a[0] = along(cosine, phase + float(n), radius);
            a[1] = along(sine, phase + float(n), radius);
            const GtePoint inner_before = inner, outer_before = outer;
            inner = chip.project(a);
            b[0] = along(cosine, phase + float(4 + n), radius + 64);
            b[1] = along(sine, phase + float(4 + n), radius + 64);
            outer = chip.project(b);
            words[1] = inner_before.screen;
            words[4] = outer_before.screen;
            words[0] = words[6] = 0x3E404040;
            words[3] = words[9] = 0x404040;
            words[2] = 0x7D526000;
            words[5] = 0x2E7F00;
            words[7] = inner.screen;
            words[8] = 0x601F;
            words[10] = outer.screen;
            words[11] = 0x7F1F;
            Shape& band = new_shape(shapes, chip.depths[3] >> 2, item, 12);
            std::copy_n(words, 12, band.packet + 1);
            float_corners(band, exact, std::array{inner_before, outer_before, inner, outer});
        }
    }
}

void make_laser_beam_item(const GameFrame& frame, const LaserBeamDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t place[4], turn[4];
    std::copy_n(draw.place, 4, place);
    std::copy_n(draw.turn, 4, turn);
    float counter = float(draw.frame_counter), rings = float(draw.rings);
    if (!exact && moving) {
        counter += g_progress - 1;
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const LaserBeamDraw& earlier = g_game_frames[g_before].laser_beams[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                const float way = float(draw.place[i]) - float(earlier.place[i]);
                place[i] = int16_t(std::lround(float(earlier.place[i]) + way * g_progress));
                turn[i] = int16_t(std::lround(around(float(earlier.turn[i]) / 64, float(draw.turn[i]) / 64,
                                                     g_progress) * 64));
            }
            rings = float(earlier.rings) + float(draw.rings - earlier.rings) * g_progress;
        }
    }
    make_laser_beam(draw, view, place, turn, counter, rings, exact, item, shapes);
}

// Hit sparks (DrawHitSparks). A ray is made line first, as the game's list draws a drawing mode before its line.
void make_hit_sparks(const HitSparksDraw& draw, const View& view, const SparkRay* rays, uint32_t brightness, bool exact,
                     int item, std::vector<Shape>& shapes)
{
    for (size_t i = 0; i < draw.rays; ++i) {
        int32_t start[3], end[3];
        gte_point(view, rays[i].start, start);
        gte_point(view, rays[i].end, end);
        const GtePoint near_end = gte_project(draw.camera, start), far_end = gte_project(draw.camera, end);
        const int place = int16_t(far_end.depth >> 2);
        if (place > draw.point_distance || place < kNearestDepth) {
            continue;
        }
        Shape& line = new_shape(shapes, place, item, 4);
        uint32_t* p = line.packet;
        p[1] = ((brightness | 0x520000) << 8) | brightness;
        p[2] = near_end.screen;
        p[3] = brightness;
        p[4] = far_end.screen;
        float_corners(line, exact, std::array{near_end, far_end});
        new_shape(shapes, place, item, 1).packet[1] = game_display::kDrawingMode | kDither | kAddBlend;
    }
}

void make_hit_sparks_item(const GameFrame& frame, const HitSparksDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    const SparkRay* rays = frame.spark_rays.data() + draw.first_ray;
    uint32_t brightness = draw.brightness;
    std::vector<SparkRay> between;
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const GameFrame& earlier_frame = g_game_frames[g_before];
            const HitSparksDraw& earlier = earlier_frame.hit_sparks[size_t(draw.before)];
            const SparkRay* earlier_rays = earlier_frame.spark_rays.data() + earlier.first_ray;
            between.assign(rays, rays + draw.rays);
            for (size_t i = 0; i < std::min(draw.rays, earlier.rays); ++i) {
                for (int k = 0; k < 3; ++k) {
                    between[i].start[k] = int16_t(go_between(earlier_rays[i].start[k], rays[i].start[k]));
                    between[i].end[k] = int16_t(go_between(earlier_rays[i].end[k], rays[i].end[k]));
                }
            }
            rays = between.data();
            brightness = uint32_t(std::lround(float(earlier.brightness) +
                                              (float(draw.brightness) - float(earlier.brightness)) * g_progress));
        }
    }
    make_hit_sparks(draw, view, rays, brightness, exact, item, shapes);
}

// The Drill Arm's spin (DrawDrillArmSpin). Its radii and grays are drawn at random every frame, from the seed.
void make_drill_spin(const DrillSpinDraw& draw, const View& view, const int16_t* turn, const int16_t* hand,
                     int brightness, bool exact, int item, std::vector<Shape>& shapes)
{
    const View spin_view = turned_in_view(view, turn, hand);
    GteProjector chip(spin_view, draw.camera);
    const int shift = 12 - draw.camera.map_scale_shift;
    uint32_t seed = draw.seed;
    for (int ring = 0; ring < 16; ++ring) {
        uint32_t random = next_seed(seed);
        const int inner = int(((random & 0x1F) + 24) * uint32_t(16 - ring) >> 3);
        random = next_seed(random);
        const int outer = inner + int(random & 7) + ring * 2;
        seed = next_seed(random);
        uint32_t gray = (uint32_t(ring >> 1) + (seed & 7) + 2) * uint32_t(brightness) >> 4;
        gray = gray | (gray << 8 | gray) << 8;
        const int16_t z = int16_t(-ring << 4);
        int angle = 0;
        auto at = [&](int radius, int16_t* point) {
            point[0] = int16_t(g_cosTable64[angle] * radius >> shift);
            point[1] = int16_t(g_sinTable64[angle] * radius >> shift);
            point[2] = z;
        };
        int16_t point[3];
        at(inner, point);
        GtePoint inner_corner = chip.project(point);
        at(outer, point);
        GtePoint outer_corner = chip.project(point);
        for (int piece = 0; piece < 16; ++piece) {
            angle = (angle + 4) & 0x3F;
            at(inner, point);
            const GtePoint next_inner = chip.project(point);
            at(outer, point);
            const GtePoint next_outer = chip.project(point);
            const int place = std::max(chip.depths[3] >> 2, 1);
            Shape& shape = new_shape(shapes, place, item, 8);
            uint32_t* p = shape.packet;
            p[1] = gray | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
            p[2] = inner_corner.screen;
            p[3] = gray;
            p[4] = outer_corner.screen;
            p[5] = gray | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
            p[6] = next_inner.screen;
            p[7] = gray;
            p[8] = next_outer.screen;
            float_corners(shape, exact, std::array{inner_corner, outer_corner, next_inner, next_outer});
            new_shape(shapes, place, item, 1).packet[1] = game_display::kDrawingMode | kDither | kAddBlend;
            inner_corner = next_inner;
            outer_corner = next_outer;
        }
    }
}

// The rings keep the sizes and grays the game drew for the frame
void make_drill_spin_item(const GameFrame& frame, const DrillSpinDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t turn[4], hand[4];
    std::copy_n(draw.turn, 4, turn);
    std::copy_n(draw.hand, 4, hand);
    int brightness = draw.brightness;
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const DrillSpinDraw& earlier = g_game_frames[g_before].drill_spins[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                turn[i] = angle_between(earlier.turn[i], draw.turn[i]);
                hand[i] = int16_t(go_between(earlier.hand[i], draw.hand[i]));
            }
            brightness = go_between(earlier.brightness, draw.brightness);
        }
    }
    make_drill_spin(draw, view, turn, hand, brightness, exact, item, shapes);
}

// The Crusher's blast rings (DrawCrusherBlastMesh), with the pieces starting between the table's steps as the counter
// goes in fractions.
void make_crusher_rings(const CrusherRingsDraw& draw, const View& view, const int16_t* place, const int16_t (*turns)[4],
                        int radius, int time_left, double counter, bool exact, int item, std::vector<Shape>& shapes)
{
    const uint32_t brightness = time_left >= 16 ? 128 : uint32_t(time_left) << 3;
    const uint32_t color = ((brightness | 0x3E00) << 8 | brightness) << 8 | brightness;
    const double start = std::fmod(counter, 4.0);
    for (int ring = 0; ring < 3; ++ring) {
        const View ring_view = turned_in_view(view, turns[ring], place);
        GteProjector chip(ring_view, draw.camera);
        const uint32_t outer = uint32_t(radius + ring * 32), inner = uint32_t(int(radius + ring * 32) >> 1);
        auto at = [&](double angle, uint32_t size, int16_t* point) {
            if (angle == std::floor(angle)) {
                const int step = int(angle) & 63;
                point[0] = int16_t(uint32_t(int32_t(g_cosTable64[step])) * size >> 12);
                point[1] = int16_t(uint32_t(int32_t(g_sinTable64[step])) * size >> 12);
            } else {
                const double scale = double(int32_t(size)) / 4096;
                point[0] = int16_t(std::floor(double(table_at(g_cosTable64, angle)) * scale));
                point[1] = int16_t(std::floor(double(table_at(g_sinTable64, angle)) * scale));
            }
            point[2] = 0;
        };
        int16_t point[3];
        at(start + 60, inner, point);
        GtePoint inner_corner = chip.project(point);
        at(start + 60, outer, point);
        GtePoint outer_corner = chip.project(point);
        for (int piece = 0; piece < 16; ++piece) {
            at(start + piece * 4, inner, point);
            const GtePoint next_inner = chip.project(point);
            at(start + piece * 4, outer, point);
            const GtePoint next_outer = chip.project(point);
            Shape& shape = new_shape(shapes, std::max(chip.average_place(), 1), item, 12);
            uint32_t* p = shape.packet;
            p[1] = color;
            p[2] = inner_corner.screen;
            p[3] = 0x7D90BFA0;
            p[4] = color;
            p[5] = outer_corner.screen;
            p[6] = 0x2FA0A0;
            p[7] = color;
            p[8] = next_inner.screen;
            p[9] = 0xBFBF;
            p[10] = color;
            p[11] = next_outer.screen;
            p[12] = 0xA0BF;
            float_corners(shape, exact, std::array{inner_corner, outer_corner, next_inner, next_outer});
            inner_corner = next_inner;
            outer_corner = next_outer;
        }
    }
}

void make_crusher_rings_item(const GameFrame& frame, const CrusherRingsDraw& draw, bool exact, bool moving, int item,
                             std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t place[4] = {draw.place[0], draw.place[1], draw.place[2], 0};
    int16_t turns[3][4];
    std::memcpy(turns, draw.turns, sizeof(turns));
    int radius = draw.radius, time_left = draw.time_left;
    double counter = draw.counter;
    if (!exact && moving) {
        counter += double(g_progress) - 1;
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const CrusherRingsDraw& earlier = g_game_frames[g_before].crusher_rings[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                place[i] = int16_t(go_between(earlier.place[i], draw.place[i]));
                for (int ring = 0; ring < 3; ++ring) {
                    turns[ring][i] = angle_between(earlier.turns[ring][i], draw.turns[ring][i]);
                }
            }
            radius = go_between(earlier.radius, draw.radius);
            time_left = go_between(earlier.time_left, draw.time_left);
        }
    }
    make_crusher_rings(draw, view, place, turns, radius, time_left, counter, exact, item, shapes);
}

// The Aqua Blaster's spray (DrawAquaBlasterStreamTrail)
void make_spray(const SprayDraw& draw, const View& view, const SprayStreak* streaks, size_t count, bool exact, int item,
                std::vector<Shape>& shapes)
{
    for (size_t n = 0; n < count; ++n) {
        const SprayStreak& streak = streaks[n];
        GteLastPoints chip;
        const int16_t* points[3] = {streak.from, streak.to, streak.to};
        GtePoint corners[2];
        for (int i = 0; i < 3; ++i) {
            int32_t in_front[3];
            gte_point(view, points[i], in_front);
            chip.push(gte_project(draw.camera, in_front));
            if (i < 2) {
                corners[i] = chip.points[2];
            }
        }
        const int place = chip.depths[3] >> 2;
        if (place > draw.farthest || place < kNearestDepth) {
            continue;
        }
        Shape& line = new_shape(shapes, place, item, 4);
        uint32_t* p = line.packet;
        p[1] = uint32_t(streak.life) * 0x20101 + 0x52040202;
        p[2] = corners[0].screen;
        p[3] = uint32_t(streak.life + 2) * 0x60603;
        p[4] = corners[1].screen;
        float_corners(line, exact, corners);
        Shape& mode = new_shape(shapes, place, item, 2);
        mode.packet[1] = game_display::kDrawingMode | kDither | kAddBlend;
        mode.packet[2] = 0;
    }
}

// Each drop's streak goes from the one it drew in the frame before while it falls on; a drop starting anew is drawn
// where its frame has it
void make_spray_item(const GameFrame& frame, const SprayDraw& draw, bool exact, bool moving, int item,
                     std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    std::vector<SprayStreak> streaks(frame.spray_streaks.begin() + std::ptrdiff_t(draw.first_streak),
                                     frame.spray_streaks.begin() + std::ptrdiff_t(draw.first_streak + draw.streaks));
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const GameFrame& before = g_game_frames[g_before];
            const SprayDraw& earlier = before.sprays[size_t(draw.before)];
            for (SprayStreak& streak : streaks) {
                for (size_t n = 0; n < earlier.streaks; ++n) {
                    const SprayStreak& then = before.spray_streaks[earlier.first_streak + n];
                    if (then.drop != streak.drop || then.life != streak.life + 1) {
                        continue;
                    }
                    for (int i = 0; i < 3; ++i) {
                        streak.from[i] = int16_t(go_between(then.from[i], streak.from[i]));
                        streak.to[i] = int16_t(go_between(then.to[i], streak.to[i]));
                    }
                    break;
                }
            }
        }
    }
    make_spray(draw, view, streaks.data(), streaks.size(), exact, item, shapes);
}

// The Blade Arm's beam (DrawZetsabreBeam). colors[n] is the beam's color table at n less the frame counter.
void make_blade_arm_beam(const BladeArmBeamDraw& draw, const View& view, const int16_t (*places)[3],
                         const uint16_t* pitch, const uint16_t* yaw, const uint32_t* colors, bool exact, int item,
                         std::vector<Shape>& shapes)
{
    constexpr uint32_t kMode = game_display::kDrawingMode | kDither | kAddBlend;
    constexpr uint32_t kQuad = (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
    const Camera& camera = draw.camera;
    const int shift = camera.map_scale_shift;
    auto along = [&](int pitch_now, int yaw_now, int32_t* out) {
        EntityRotation angles = {int16_t(pitch_now), int16_t(yaw_now), 0};
        const LongVector moved = RotateVectorYXZ(&angles, 0, 0, -draw.length);
        out[0] = moved.x;
        out[1] = moved.y;
        out[2] = moved.z;
    };
    GteProjector chip(view, camera);
    auto scaled = [shift](const int16_t* point, int16_t* out) {
        for (int i = 0; i < 3; ++i) {
            out[i] = int16_t(point[i] << shift);
        }
    };
    int16_t depth = 0;
    auto width_at = [&](const int16_t* point) {
        GtePoint middle;
        return render_width(view, camera, point, (draw.size + 1) * 4, draw.farthest * 4, middle, &depth);
    };
    auto blade_point = [&](const int16_t* point) {
        int16_t at[3];
        scaled(point, at);
        return chip.project(at);
    };
    // The blade's middle and the corners of its square, in the order of the pieces that reach them
    struct BladeEnd {
        GtePoint middle;
        GtePoint corners[4];
    };
    auto blade_end = [](const GtePoint& middle, int half) {
        auto corner = [&](int dx, int dy) {
            return on_screen_from(middle, screen_word(int16_t(middle.screen) + dx, int16_t(middle.screen >> 16) + dy));
        };
        return BladeEnd{middle, {corner(-half, -half), corner(half, half), corner(half, -half), corner(-half, half)}};
    };

    // The blade in 2 lengths, each a drawing mode and 4 pieces from its middle line out to black corners
    int16_t position[3] = {places[0][0], places[0][1], places[0][2]};
    int32_t blade[4];
    along(int16_t(pitch[0]), int16_t(yaw[0]), blade);
    GtePoint middle = blade_point(position);
    int half = width_at(position);
    for (int segment = 0; segment < 2; ++segment) {
        const uint32_t near_color = colors[segment] | kQuad, far_color = colors[segment + 1];
        const BladeEnd near = blade_end(middle, half);
        for (int i = 0; i < 3; ++i) {
            position[i] = int16_t(position[i] + (blade[i] >> 16));
        }
        middle = blade_point(position);
        half = segment == 1 ? 0 : width_at(position);
        const BladeEnd far = blade_end(middle, half);
        const int place = std::max<int>(depth, 1);
        for (int piece = 3; piece >= 0; --piece) {
            add_trail_piece(shapes, place, item, exact, piece & 1, near.corners[piece], near.middle, near_color,
                            far.corners[piece], far.middle, far_color);
        }
        uint32_t* mode = new_shape(shapes, place, item, 2).packet;
        mode[1] = kMode;
        mode[2] = 0;
    }

    // The trail between the older blades, newest first, each cut into 4 steps of 3 bands along the blade
    for (int age = 0; age < 7; ++age) {
        const int16_t start_angles[2] = {int16_t(pitch[age]), int16_t(yaw[age])};
        // The differences wrap at 4096
        const int16_t change[2] = {int16_t(int16_t(uint32_t(pitch[age + 1] - start_angles[0]) << 4) >> 4),
                                   int16_t(int16_t(uint32_t(yaw[age + 1] - start_angles[1]) << 4) >> 4)};
        const uint32_t start = colors[age], end = colors[age + 1];
        auto mixed = [&](uint32_t start_weight, uint32_t end_weight, uint32_t brightness) {
            uint32_t color = 0;
            for (int byte = 0; byte < 24; byte += 8) {
                const uint32_t mix = (start >> byte & 0xFF) * start_weight + (end >> byte & 0xFF) * end_weight;
                color |= (mix * brightness >> 10 & 0xFF) << byte;
            }
            return color;
        };
        auto bright = [](uint32_t fade, int band) { return std::min(fade * uint32_t(band * 7) >> 4, 0xFFu); };
        for (int step = 0; step < 4; ++step) {
            int32_t way_a[4], way_b[4];
            along(start_angles[0] + (change[0] * step >> 2), start_angles[1] + (change[1] * step >> 2), way_a);
            along(start_angles[0] + (change[0] * (step + 1) >> 2), start_angles[1] + (change[1] * (step + 1) >> 2), way_b);
            const int16_t* from = places[age];
            const int16_t* to = places[age + 1];
            int16_t edge_a[3], edge_b[3];
            for (int i = 0; i < 3; ++i) {
                edge_a[i] = int16_t(from[i] + ((to[i] - from[i]) * step >> 2));
                edge_b[i] = int16_t(from[i] + ((to[i] - from[i]) * (step + 1) >> 2));
            }
            GtePoint screen_a = chip.project(edge_a);
            GtePoint screen_b = chip.project(edge_b);
            const uint32_t fade = uint32_t(128 - age * 16 - step * 4), next_fade = fade - 4;
            for (int band = 0; band < 3; ++band) {
                uint32_t words[8];
                words[0] = kQuad | mixed(4 - step, step, bright(fade, band));
                words[2] = mixed(3 - step, step + 1, bright(next_fade, band));
                words[4] = band == 2 ? 0 : mixed(4 - step, step, bright(fade, band + 1));
                words[6] = band == 2 ? 0 : mixed(3 - step, step + 1, bright(next_fade, band + 1));
                const int advance = (band & 1) + 1;
                for (int i = 0; i < 3; ++i) {
                    edge_a[i] = int16_t(edge_a[i] + (way_a[i] * advance >> 17));
                    edge_b[i] = int16_t(edge_b[i] + (way_b[i] * advance >> 17));
                }
                const GtePoint before_a = screen_a, before_b = screen_b;
                screen_a = chip.project(edge_a);
                screen_b = chip.project(edge_b);
                const GtePoint corners[4] = {before_a, before_b, screen_a, screen_b};
                for (int i = 0; i < 4; ++i) {
                    words[1 + 2 * i] = corners[i].screen;
                }
                const int place = std::max(chip.depths[3] >> 2, 1);
                Shape& shape = new_shape(shapes, place, item, 8);
                std::copy_n(words, 8, shape.packet + 1);
                float_corners(shape, exact, corners);
                uint32_t* mode = new_shape(shapes, place, item, 2).packet;
                mode[1] = kMode;
                mode[2] = 0;
            }
        }
    }
}

// Each age's place and blade angles go between frames from the frame before's next newer age, so the trail slides
// along its own path, and the colors go on between the table's
void make_blade_arm_beam_item(const GameFrame& frame, const BladeArmBeamDraw& draw, bool exact, bool moving, int item,
                              std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t places[8][3];
    uint16_t pitch[8], yaw[8];
    std::memcpy(places, draw.places, sizeof(places));
    std::memcpy(pitch, draw.pitch, sizeof(pitch));
    std::memcpy(yaw, draw.yaw, sizeof(yaw));
    uint32_t colors[16];
    for (int n = 0; n < 16; ++n) {
        colors[n] = g_zetsabreBeamColors[(n - draw.frame_counter) & 15];
    }
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const BladeArmBeamDraw& earlier = g_game_frames[g_before].blade_arm_beams[size_t(draw.before)];
            for (int age = 0; age < 8; ++age) {
                const int16_t* from = earlier.places[age];
                int16_t* to = places[age];
                for (int i = 0; i < 3; ++i) {
                    to[i] = int16_t(go_between(from[i], to[i]));
                }
                pitch[age] = uint16_t(angle_between(int16_t(earlier.pitch[age]), int16_t(pitch[age])));
                yaw[age] = uint16_t(angle_between(int16_t(earlier.yaw[age]), int16_t(yaw[age])));
            }
            for (int n = 0; n < 16; ++n) {
                colors[n] = color_between(g_zetsabreBeamColors[(n - earlier.frame_counter) & 15], colors[n]);
            }
        }
    }
    make_blade_arm_beam(draw, view, places, pitch, yaw, colors, exact, item, shapes);
}

// The Shield Arm's shield (DrawShieldArmShield). frame (the shield's own count) and phase (the frame counter halved)
// may lie between the game's whole steps.
void make_shield(const ShieldDraw& draw, const View& view, const int16_t* center, int turn, int radius, double frame,
                 double phase, bool exact, int item, std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    const int16_t angles[4] = {0, int16_t(turn), 0, 0};
    const View shield_view = turned_in_view(view, angles, center);
    GteProjector chip(shield_view, camera);
    // The colors blend from one of the shield's 8 to the next over 4 frames
    const double quarters = frame / 4;
    const int step = int(std::floor(quarters));
    const double mix = (quarters - step) * 64;
    const uint32_t color_now = g_shieldArmShieldColors[step & 7], color_next = g_shieldArmShieldColors[(step + 1) & 7];
    auto blended = [&](int ring) {
        double wave = std::fmod(ring + phase, 16.0);
        wave = std::abs((wave < 0 ? wave + 16 : wave) - 8);
        uint32_t out = 0;
        for (int byte = 0; byte < 24; byte += 8) {
            const double a = (color_now >> byte) & 0xFF, b = (color_next >> byte) & 0xFF;
            out |= uint32_t(std::floor((a * (64 - mix) + b * mix) * wave / 1024)) << byte;
        }
        return out;
    };
    const int16_t* const cosine = g_cosTable64;
    const int16_t* const sine = g_sinTable64;
    const int shift = 12 - camera.map_scale_shift;
    for (int ring = 0; ring < 8; ++ring) {
        const int angle = ((ring - 4) * 4) & 63, tilt = ((ring - 3) * 4) & 63;
        const int radial_a = radius * cosine[angle] >> 12, radial_b = radius * cosine[tilt] >> 12;
        int16_t first[3] = {int16_t(radial_a * cosine[0] >> shift), int16_t(radius * sine[angle] >> shift),
                            int16_t(radial_a * sine[0] >> shift)};
        int16_t second[3] = {int16_t(radial_b * cosine[0] >> shift), int16_t(radius * sine[tilt] >> shift),
                             int16_t(radial_b * sine[0] >> shift)};
        GtePoint screen_a = chip.project(first);
        GtePoint screen_b = chip.project(second);
        const uint32_t color_a = blended(ring) | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
        const uint32_t color_b = blended(ring + 1);
        for (int longitude = 4; longitude <= 64; longitude += 4) {
            const int at = longitude & 63;
            const GtePoint old_a = screen_a, old_b = screen_b;
            first[0] = int16_t(radial_a * cosine[at] >> shift);
            first[2] = int16_t(radial_a * sine[at] >> shift);
            screen_a = chip.project(first);
            second[0] = int16_t(radial_b * cosine[at] >> shift);
            second[2] = int16_t(radial_b * sine[at] >> shift);
            screen_b = chip.project(second);
            if (chip.facing() <= 0) {
                continue;
            }
            const int place = std::max(chip.depths[3] >> 2, 1);
            const uint32_t words[8] = {color_a, old_a.screen,    color_b, old_b.screen,
                                       color_a, screen_a.screen, color_b, screen_b.screen};
            Shape& shape = new_shape(shapes, place, item, 8);
            std::copy_n(words, 8, shape.packet + 1);
            float_corners(shape, exact, std::array{old_a, old_b, screen_a, screen_b});
            uint32_t* mode = new_shape(shapes, place, item, 2).packet;
            mode[1] = game_display::kDrawingMode | kDither | kAddBlend;
            mode[2] = 0;
        }
    }
}

// MegaMan's place, the spin and the radius go between frames from the frame before's, and the colors and the
// brightness wave run on between the game's steps. The wave stays within a quarter of a step of the game's.
void make_shield_item(const GameFrame& frame, const ShieldDraw& draw, bool exact, bool moving, int item,
                      std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t center[3] = {draw.center[0], draw.center[1], draw.center[2]};
    int turn = int16_t(draw.frame_counter << 2), radius = draw.radius;
    double count = draw.frame, phase = draw.frame_counter >> 1;
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        turn = angle_between(int16_t((draw.frame_counter - 1) * 4), int16_t(turn));
        phase = (draw.frame_counter + double(g_progress) - 1.5) / 2;
        if (draw.before >= 0) {
            const ShieldDraw& earlier = g_game_frames[g_before].shields[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                center[i] = int16_t(go_between(earlier.center[i], center[i]));
            }
            radius = go_between(earlier.radius, radius);
            count = earlier.frame + uint8_t(draw.frame - earlier.frame) * double(g_progress);
        }
    }
    make_shield(draw, view, center, turn, radius, count, phase, exact, item, shapes);
}

struct TrailPlace {
    int16_t place[4];
    int spread;
    uint32_t color;
};

// MegaMan's status trail (DrawPlayerStatusTrails). A segment is made second half first, since the game's list draws
// the drawing mode, then the first half, then the second.
void make_trail(const TrailDraw& draw, const View& view, const TrailPlace* points, size_t count, bool exact, int item,
                std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    struct OnScreen {
        GtePoint middle, left, right;
        int place;
    };
    auto see = [&](const TrailPlace& point, OnScreen& out) {
        int32_t in_front[3];
        gte_point(view, point.place, in_front);
        if (in_front[2] > draw.point_distance * 4 || in_front[2] < kNearestDepth) {
            return false;
        }
        uint32_t screen;
        ProjectScreenPoint(in_front[0], in_front[1], in_front[2], camera.h, camera.center_x, camera.center_y, &screen);
        if (!on_screen(screen)) {
            return false;
        }
        const int16_t x = int16_t(in_front[0]), y = int16_t(in_front[1]), z = int16_t(in_front[2]);
        const int32_t cut[3] = {x, y, z};
        uint32_t side;
        out.middle = gte_project(camera, cut);
        ProjectScreenPoint(int16_t(point.spread + in_front[0]), y, z, camera.h, camera.center_x, camera.center_y, &side);
        const int middle_x = int16_t(out.middle.screen), middle_y = int16_t(out.middle.screen >> 16);
        const int reach = std::abs(int16_t(side) - middle_x) << camera.map_scale_shift;
        out.left = on_screen_from(out.middle, screen_word(middle_x - reach, middle_y));
        out.right = on_screen_from(out.middle, screen_word(middle_x + reach, middle_y));
        out.place = std::max<int>(int16_t(in_front[2] >> 2), 1);
        return true;
    };
    OnScreen before;
    if (count == 0 || !see(points[0], before)) {
        return;
    }
    for (size_t j = 1; j < count; ++j) {
        OnScreen now;
        if (!see(points[j], now)) {
            break;
        }
        const uint32_t near = points[j - 1].color, far = points[j].color;
        add_trail_piece(shapes, now.place, item, exact, true, before.right, before.middle, near, now.right, now.middle,
                        far);
        add_trail_piece(shapes, now.place, item, exact, false, before.left, before.middle, near, now.left, now.middle,
                        far);
        new_shape(shapes, now.place, item, 1).packet[1] = draw.mode;
        before = now;
    }
}

// The newest reaches as far as the next one, each older point a width further and a color step darker
std::vector<TrailPlace> trail_places(const GameFrame& frame, const TrailDraw& draw)
{
    std::vector<TrailPlace> places(draw.points);
    const uint32_t start = (uint32_t(draw.color_step) * uint32_t(draw.count)) |
                           (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
    for (size_t j = 0; j < draw.points; ++j) {
        std::memcpy(places[j].place, frame.trail_points[draw.first_point + j].place, sizeof(places[j].place));
        places[j].spread = draw.width * std::max<int>(int(j), 1);
        places[j].color = start - uint32_t(j) * uint32_t(draw.color_step);
    }
    return places;
}

void make_trail_item(const GameFrame& frame, const TrailDraw& draw, bool exact, bool moving, int item,
                     std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    std::vector<TrailPlace> places = trail_places(frame, draw);
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const GameFrame& earlier_frame = g_game_frames[g_before];
            const TrailDraw& earlier = earlier_frame.trails[size_t(draw.before)];
            const std::vector<TrailPlace> then = trail_places(earlier_frame, earlier);
            // The newest point goes from the frame before's newest, since its place in the history held the oldest
            // point then
            for (size_t j = 0; j < places.size() && !then.empty(); ++j) {
                const int history_place = frame.trail_points[draw.first_point + j].history_place;
                size_t k = j == 0 ? 0 : 1;
                while (j > 0 && k < then.size() &&
                       earlier_frame.trail_points[earlier.first_point + k].history_place != history_place) {
                    ++k;
                }
                if (k == then.size()) {
                    continue;
                }
                const TrailPlace& from = then[k];
                for (int i = 0; i < 3; ++i) {
                    places[j].place[i] = int16_t(go_between(from.place[i], places[j].place[i]));
                }
                places[j].spread = go_between(from.spread, places[j].spread);
                places[j].color = (places[j].color & 0xFF000000) | color_between(from.color, places[j].color);
            }
        }
    }
    make_trail(draw, view, places.data(), places.size(), exact, item, shapes);
}

// The Shining Laser's unit stays where it was made while the beam starts at MegaMan's hand, so what the unit draws at
// the beam's start moves with that start between frames. The beam's place is in the camera's units, larger by the
// map's scale.
void match_laser_starts(GameFrame& now, const GameFrame& before)
{
    const float scale = float(1 << now.cameras[1].map_scale_shift);
    for (const LaserBeamDraw& draw : now.laser_beams) {
        if (draw.before < 0) {
            continue;
        }
        const LaserBeamDraw& earlier = before.laser_beams[size_t(draw.before)];
        for (ObjectTurn& turn : now.turns) {
            if (turn.owner == draw.owner && turn.generation == draw.generation && turn.paired) {
                for (int i = 0; i < 3; ++i) {
                    turn.came[i] = float(earlier.place[i] - draw.place[i]) / scale;
                }
            }
        }
    }
}

}  // namespace frame_interpolation

extern "C" {

void BeginFILaserBeam(const void* place, const void* turn, int level, int rings)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    const ObjectTurn* turn_now = frame.open_turns.empty() ? nullptr : &frame.turns[frame.open_turns.back()];
    LaserBeamDraw& draw = begin_draw(frame.laser_beams, turn_now ? turn_now->owner : nullptr);
    draw.generation = turn_now ? turn_now->generation : 0;
    std::memcpy(draw.place, place, sizeof(draw.place));
    std::memcpy(draw.turn, turn, sizeof(draw.turn));
    draw.level = level;
    draw.rings = rings;
    draw.frame_counter = g_frameCounter;
}

void BeginFIHitSparks(const void* burst, unsigned brightness)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    HitSparksDraw& draw = begin_draw(frame.hit_sparks, burst);
    draw.point_distance = g_pointDrawDistance;
    draw.brightness = brightness;
    draw.first_ray = frame.spark_rays.size();
}

void AddFIHitSparkRay(const void* start, const void* end)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (HitSparksDraw* burst = drawing(frame.hit_sparks)) {
        SparkRay ray{};
        std::memcpy(ray.start, start, sizeof(ray.start));
        std::memcpy(ray.end, end, sizeof(ray.end));
        frame.spark_rays.push_back(ray);
        ++burst->rays;
    }
}

void BeginFIStatusTrail(const void* owner, const void* newest, int index, int count, int width, unsigned mode,
                        int color_step)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    TrailDraw& draw = begin_draw(frame.trails, owner);
    draw.point_distance = g_pointDrawDistance;
    draw.mode = mode;
    draw.color_step = color_step;
    draw.count = count;
    draw.width = width;
    draw.first_point = frame.trail_points.size();
    AddFIStatusTrailPoint(newest, index);
}

void AddFIStatusTrailPoint(const void* place, int index)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (TrailDraw* trail = drawing(frame.trails)) {
        TrailPoint point{};
        point.history_place = index & 0xF;
        std::memcpy(point.place, place, sizeof(point.place));
        frame.trail_points.push_back(point);
        ++trail->points;
    }
}

void EndFIStatusTrail()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].trails, ItemKind::kTrail);
}

void BeginFIDrillSpin(const void* spin, const int16_t* turn, const int16_t* hand, int brightness, uint32_t seed)
{
    using namespace frame_interpolation;
    DrillSpinDraw& draw = begin_draw(g_game_frames[g_building].drill_spins, spin);
    std::copy_n(turn, 3, draw.turn);
    std::copy_n(hand, 3, draw.hand);
    draw.brightness = brightness;
    draw.seed = seed;
}

void EndFIDrillSpin()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].drill_spins, ItemKind::kDrillSpin);
}

void BeginFICrusherRings(const void* blast, int x, int y, int z, const int16_t* turns, int radius, int time_left,
                         int counter)
{
    using namespace frame_interpolation;
    CrusherRingsDraw& draw = begin_draw(g_game_frames[g_building].crusher_rings, blast);
    draw.place[0] = int16_t(x);
    draw.place[1] = int16_t(y);
    draw.place[2] = int16_t(z);
    std::memcpy(draw.turns, turns, sizeof(draw.turns));
    draw.radius = radius;
    draw.time_left = time_left;
    draw.counter = uint8_t(counter);
}

void EndFICrusherRings()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].crusher_rings, ItemKind::kCrusherRings);
}

void BeginFISpray(const void* spray)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    SprayDraw& draw = begin_draw(frame.sprays, spray);
    draw.first_streak = frame.spray_streaks.size();
    draw.farthest = g_pointDrawDistance;
}

void AddFISprayStreak(int drop, const int16_t* from, const int16_t* to, int life)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (SprayDraw* spray = drawing(frame.sprays)) {
        SprayStreak streak{};
        streak.drop = drop;
        std::copy_n(from, 3, streak.from);
        std::copy_n(to, 3, streak.to);
        streak.life = life;
        frame.spray_streaks.push_back(streak);
        ++spray->streaks;
    }
}

void EndFISpray()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].sprays, ItemKind::kSpray);
}

void EndFIHitSparks()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].hit_sparks, ItemKind::kHitSparks);
}

void EndFILaserBeam()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].laser_beams, ItemKind::kLaserBeam);
}

void BeginFIBladeArmBeam(const void* beam, int length, int size, int head, const short* places,
                         const unsigned short* pitch, const unsigned short* yaw)
{
    using namespace frame_interpolation;
    BladeArmBeamDraw& draw = begin_draw(g_game_frames[g_building].blade_arm_beams, beam);
    draw.length = length;
    draw.size = size;
    draw.farthest = g_pointDrawDistance;
    draw.frame_counter = g_frameCounter;
    for (int age = 0; age < 8; ++age) {
        const int at = (head - age) & 7;
        std::copy_n(places + 4 * at, 3, draw.places[age]);
        draw.pitch[age] = pitch[at];
        draw.yaw[age] = yaw[at];
    }
}

void EndFIBladeArmBeam()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].blade_arm_beams, ItemKind::kBladeArmBeam);
}

void BeginFIShield(const void* shield, int x, int y, int z, int radius, int frame)
{
    using namespace frame_interpolation;
    ShieldDraw& draw = begin_draw(g_game_frames[g_building].shields, shield);
    draw.center[0] = int16_t(x);
    draw.center[1] = int16_t(y);
    draw.center[2] = int16_t(z);
    draw.radius = radius;
    draw.frame = uint8_t(frame);
    draw.frame_counter = g_frameCounter;
}

void EndFIShield()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].shields, ItemKind::kShield);
}

}  // extern "C"
