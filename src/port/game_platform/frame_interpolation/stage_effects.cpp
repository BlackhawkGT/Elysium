#include "game_platform/frame_interpolation/internal.h"

extern "C" {
#include "quad_drawing.h"
#include "spinning_star_flash_work.h"
#include "ps1_libgte.h"
}

namespace frame_interpolation {

// A band of the Forbidden Island storm's backdrop. Between frames its scroll goes the shorter way around its 256 steps,
// with a column more at each end of a row.
void make_storm_band_item(const GameFrame& frame, const StormBandDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    double scroll = draw.scroll;
    if (!exact && moving && draw.before >= 0 && !frame.cut[1]) {
        const StormBandDraw& earlier = g_game_frames[g_before].storm_bands[size_t(draw.before)];
        int step = draw.scroll - earlier.scroll;
        step -= 256 * int(std::lround(step / 256.0));
        scroll = draw.scroll - step * double(1 - g_progress);
    }
    auto offsets = [&](double s, double& offset, int& texture) {
        const double whole_tiles = std::floor(s / 32), rest = s - 32 * whole_tiles;
        offset = draw.rightward ? rest - 32 : -rest;
        texture = draw.rightward ? -32 * int(whole_tiles) : 32 * int(whole_tiles);
    };
    double offset_now, offset;
    int texture_now, texture;
    offsets(draw.scroll, offset_now, texture_now);
    offsets(scroll, offset, texture);
    const bool smooth = scroll != draw.scroll;
    const auto* end = reinterpret_cast<const uint32_t*>(draw.end);
    for (const auto* packet = reinterpret_cast<const uint32_t*>(draw.first); packet < end;) {
        const uint32_t length = packet_length(packet);
        const bool sprite = length == 4 && is_sized_sprite(packet[1] >> 24);
        if (!sprite || !smooth) {
            Shape& shape = new_shape(shapes, -1, item, length);
            std::copy_n(packet + 1, length, shape.packet + 1);
            packet += length + 1;
            continue;
        }
        // A row is the sprites that follow at the same height
        const uint32_t* row = packet;
        const int y = packet_y(row[2]);
        int first = INT_MAX, last = INT_MIN;
        for (; packet < end && packet_length(packet) == 4 && packet_y(packet[2]) == y;
             packet += packet_length(packet) + 1) {
            const int column = int(std::lround((packet_x(packet[2]) - offset_now) / 32));
            first = std::min(first, column);
            last = std::max(last, column);
        }
        for (int column = first - 1; column <= last + 1; ++column) {
            const float x = float(32 * column + offset);
            Shape& shape = new_shape(shapes, -1, item, 4);
            uint32_t* p = shape.packet;
            p[1] = row[1];
            p[2] = uint32_t(uint16_t(y)) << 16 | uint16_t(int(std::floor(x)));
            p[3] = (row[3] & 0xFFFFFF00) | ((32 * column + texture) & draw.texture_mask);
            p[4] = row[4];
            shape.floats = true;
            shape.x[0] = x;
            shape.y[0] = float(y);
        }
    }
}

// As WeatherParticles_MoveAndDraw draws it, its 360 pixels spread over the screen's width. Between frames each particle
// goes from where the game kept it, unless it started over elsewhere.
void make_weather_item(const GameFrame& frame, const WeatherDraw& draw, bool exact, bool moving, int item,
                       std::vector<Shape>& shapes)
{
    const GameFrame& before = g_game_frames[g_before];
    const WeatherDraw* earlier = !exact && moving && draw.before >= 0 ? &before.weathers[size_t(draw.before)] : nullptr;
    const int spread = 180 + draw.extra_width;
    for (size_t n = 0; n < draw.particles; ++n) {
        const WeatherParticle& now = frame.weather_particles[draw.first_particle + n];
        double x = now.x, y = now.y, depth = now.depth;
        bool smooth = false;
        for (size_t m = 0; earlier && m < earlier->particles; ++m) {
            const WeatherParticle& then = before.weather_particles[earlier->first_particle + m];
            if (then.particle != now.particle) {
                continue;
            }
            if (!now.started) {
                // The game keeps 9 bits across and down and 10 of the depth
                const int kept_x = ((then.x + 180) & 0x1FF) - 180, kept_y = then.y & 0x1FF;
                const int kept_depth = then.depth & 0x3FF;
                const double back = double(1 - g_progress);
                x += (kept_x - now.x) * back;
                y += (kept_y - now.y) * back;
                depth += (kept_depth - now.depth) * back;
                smooth = true;
            }
            break;
        }
        const int whole_depth = int(std::lround(depth));
        if (whole_depth < 100) {
            continue;
        }
        const uint32_t brightness = uint8_t(64 + (whole_depth >> 3));
        const int size = 1 + ((1024 - whole_depth) >> 8);
        Shape& shape = new_shape(shapes, whole_depth >> 1, item, 9);
        uint32_t* p = shape.packet;
        p[1] = ((0x2E00 | brightness) << 8 | brightness) << 8 | brightness;
        p[3] = 0x7C502020;
        p[5] = 0x2F203F;
        p[7] = 0x3F20;
        p[9] = 0x3F3F;
        if (!smooth) {
            const int left = now.x * spread / 180 + 160, top = now.y - 20;
            p[2] = uint32_t(uint16_t(left)) | uint32_t(top) << 16;
            p[4] = uint32_t(uint16_t(left + size)) | uint32_t(top) << 16;
            p[6] = uint32_t(top + size) << 16 | uint16_t(left);
            p[8] = uint32_t(top + size) << 16 | uint16_t(left + size);
            continue;
        }
        const float left = float(x * spread / 180 + 160), top = float(y - 20), right = left + float(size),
                    bottom = top + float(size);
        const float corners[8] = {left, top, right, top, left, bottom, right, bottom};
        shape.floats = true;
        for (int i = 0; i < 4; ++i) {
            shape.x[i] = corners[2 * i];
            shape.y[i] = corners[2 * i + 1];
        }
    }
}

// As UpdateSnowstormOverlay draws it. Between frames its place goes the shorter way around the wave's 4096 steps, with
// a column more at each side, and the wave is read between the sine table's steps. Its place follows the camera's
// turn, so it cuts with the camera.
void make_snowstorm_item(const GameFrame& frame, const SnowstormDraw& draw, bool exact, bool moving, int item,
                         std::vector<Shape>& shapes)
{
    double x = draw.x, y = draw.y;
    if (!exact && moving && draw.before >= 0 && !frame.cut[1]) {
        const SnowstormDraw& earlier = g_game_frames[g_before].snowstorms[size_t(draw.before)];
        int step_x = draw.x - earlier.x, step_y = draw.y - earlier.y;
        step_x -= 4096 * int(std::lround(step_x / 4096.0));
        step_y -= 4096 * int(std::lround(step_y / 4096.0));
        x = draw.x - step_x * double(1 - g_progress);
        y = draw.y - step_y * double(1 - g_progress);
    }
    const bool smooth = x != draw.x || y != draw.y;
    const double column_tile = std::floor(x / 32), row_tile = std::floor(y / 32);
    const double fine_x = x - 32 * column_tile, fine_y = y - 32 * row_tile;
    auto shade = [&](double along) {
        if (!smooth) {
            const int whole = int(along);
            return (rcossin_tbl[(whole & 0xFFF) * 2] * draw.amp >> 12) + draw.middle_shade;
        }
        const double low = std::floor(along);
        const int first = int(low) & 0xFFF, second = (first + 1) & 0xFFF;
        const double sine =
            rcossin_tbl[first * 2] + (rcossin_tbl[second * 2] - rcossin_tbl[first * 2]) * (along - low);
        return int(std::floor(sine * draw.amp / 4096)) + draw.middle_shade;
    };
    const int extra = (draw.extra_width + 31) >> 5;
    const int u0 = draw.mirror_u ? 31 : 0, u1 = draw.mirror_u ? 0 : 31;
    const int v0 = draw.mirror_v ? 31 : 0, v1 = draw.mirror_v ? 0 : 31;
    for (int j = 0; j < 9; ++j) {
        for (int i = -extra - (smooth ? 1 : 0); i < 11 + extra + (smooth ? 1 : 0); ++i) {
            const uint32_t s0 = uint32_t(shade(x + i * 32 + y + j * 32));
            const uint32_t s1 = uint32_t(shade(x + (i + 1) * 32 + y + j * 32));
            const uint32_t s2 = uint32_t(shade(x + i * 32 + y + (j + 1) * 32));
            const uint32_t s3 = uint32_t(shade(x + (i + 1) * 32 + y + (j + 1) * 32));
            const int tile_u = 32 * ((int(column_tile) + i) & 3), tile_v = 32 * ((int(row_tile) + j) & 3);
            const int texture_u = draw.mirror_u ? 96 - tile_u : tile_u;
            const int texture_v = draw.mirror_v ? 224 - tile_v : tile_v + 128;
            Shape& shape = new_shape(shapes, draw.place, item, 12);
            uint32_t* p = shape.packet;
            p[1] = ((s0 | 0x3E00) << 8 | s0) << 8 | s0;
            p[3] = uint32_t(u0 + texture_u) | uint32_t(v0 + texture_v) << 8 | 0x7C920000;
            p[4] = (s1 << 8 | s1) << 8 | s1;
            p[6] = uint32_t(u1 + texture_u) | uint32_t(v0 + texture_v) << 8 | 0x2E0000;
            p[7] = (s2 << 8 | s2) << 8 | s2;
            p[9] = uint32_t(v1 + texture_v) << 8 | uint32_t(u0 + texture_u);
            p[10] = (s3 << 8 | s3) << 8 | s3;
            p[12] = uint32_t(v1 + texture_v) << 8 | uint32_t(u1 + texture_u);
            const double cell_x = i * 32 - fine_x, cell_y = j * 32 - fine_y;
            if (!smooth) {
                const int left = int(cell_x), top = int(cell_y);
                p[2] = uint32_t(uint16_t(left)) | uint32_t(top) << 16;
                p[5] = uint32_t(uint16_t(left + 32)) | uint32_t(top) << 16;
                p[8] = uint32_t(uint16_t(left)) | uint32_t(top + 32) << 16;
                p[11] = uint32_t(uint16_t(left + 32)) | uint32_t(top + 32) << 16;
                continue;
            }
            const float left = float(cell_x), top = float(cell_y);
            const float corners[8] = {left, top, left + 32, top, left, top + 32, left + 32, top + 32};
            shape.floats = true;
            for (int c = 0; c < 4; ++c) {
                shape.x[c] = corners[2 * c];
                shape.y[c] = corners[2 * c + 1];
            }
        }
    }
}

// Stage 52's column of rings as Stage52Unit_DrawRingColumn draws it, with its corners on the true circle in Precise 3D
void make_ring_column(const RingColumnDraw& draw, const View& view, double counter, bool exact, int item,
                      std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    const int scale = camera.map_scale_shift;
    const bool true_circle = !exact && !g_chipCorners;
    GteLastPoints chip;
    // A corner at an angle in 4096ths of a turn, 640 units out at a sine of 1 before the map's scale
    auto corner = [&](double angle, int y) {
        if (true_circle) {
            const double turn = angle * portable_math::kGameAngleStep, radius = 4096.0 * 5 / 32 * (1 << scale);
            const float world[3] = {float(portable_math::sin(turn) * radius), float(y),
                                    float(-portable_math::cos(turn) * radius)};
            float in_front[3];
            for (int i = 0; i < 3; ++i) {
                const float* row = view.turn + 3 * i;
                in_front[i] = row[0] * world[0] + row[1] * world[1] + row[2] * world[2] + view.place[i];
            }
            const ScreenPoint screen = gte_screen(camera, in_front);
            chip.push({screen_word(int(std::floor(screen.x)), int(std::floor(screen.y))), screen.x, screen.y,
                       std::clamp(int32_t(in_front[2]), 0, 0xFFFF)});
        } else {
            const float sine = table_at(float(angle), 0), cosine = table_at(float(angle), 1);
            const int16_t place[3] = {int16_t(int(std::floor(sine * 5 / 32)) << scale), int16_t(y),
                                      int16_t(int(std::floor(-cosine * 5 / 32)) << scale)};
            int32_t in_front[3];
            gte_point(view, place, in_front);
            chip.push(gte_project(camera, in_front));
        }
        return chip.points[2];
    };
    for (int ring = 0; ring < 32; ++ring) {
        const int bottom = draw.ring_height * ring + draw.first_height, top = bottom + draw.ring_height;
        const double turn = ring & 1 ? counter : -counter;
        corner(turn, bottom);
        corner(turn, top);
        for (int piece = 0; piece < 32; ++piece) {
            // The piece before's last 2 corners are its first 2, and each half faces the camera by its 3 corners
            GtePoint corners[4] = {chip.points[1], chip.points[2]};
            corners[2] = corner(turn + (piece + 1) * 128, bottom);
            const int first_half = chip.facing();
            corners[3] = corner(turn + (piece + 1) * 128, top);
            if (first_half < 0 && chip.facing() > 0) {
                continue;
            }
            int y_sum = 0;
            bool on_screen = false;
            int depth = 0;
            for (const GtePoint& at : corners) {
                const int y = int16_t(at.screen >> 16);
                y_sum += y;
                on_screen = on_screen || uint16_t(y) < kFrameHeight;
                depth = std::max(depth, at.depth);
            }
            depth >>= 2;
            if ((!on_screen && uint16_t(y_sum >> 2) >= kFrameHeight) || depth < 1 || depth > draw.farthest) {
                continue;
            }
            Shape& shape = new_shape(shapes, depth, item, 12);
            uint32_t* p = shape.packet;
            p[1] = 0x3E201020;
            p[2] = corners[0].screen;
            p[3] = 0x7C4900FF;
            p[4] = p[7] = p[10] = 0x201020;
            p[5] = corners[1].screen;
            p[6] = 0x003E3FFF;
            p[8] = corners[2].screen;
            p[9] = 0x00C0;
            p[11] = corners[3].screen;
            p[12] = 0x3FC0;
            float_corners(shape, exact, corners);
        }
    }
}

void make_ring_column_item(const GameFrame& frame, const RingColumnDraw& draw, bool exact, bool moving, int item,
                           std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    double counter = draw.frame_counter;
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        counter += double(g_progress) - 1;
    }
    make_ring_column(draw, view, counter, exact, item, shapes);
}

namespace {

// FIWeatherParticleStarted was called for the next particle
bool g_weather_particle_started = false;

// The gray of a frame of the flash, from nothing up to 96 and back over its 32 frames
uint32_t star_flash_gray(int age)
{
    const uint32_t gray = uint32_t(rcossin_tbl[(age << 7) & 0x1F80] >> 5) & 0xFF;
    return gray - (gray >> 2);
}

}  // namespace

// The spinning star flash (UpdateSpinningStarFlash), a drawing mode and 2 thin shapes reaching out from its point. Its
// turn and age go on in fractions from before the game's update, so the first frame fades in from nothing.
void make_star_flash_item(const GameFrame& frame, const StarFlashDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    const bool between = !exact && moving;
    double turn = draw.turn, age = draw.age;
    float place[3] = {float(draw.place[0]), float(draw.place[1]), float(draw.place[2])};
    if (between) {
        turn -= double(draw.drift) * double(1 - g_progress);
        age -= double(1 - g_progress);
        if (draw.before >= 0) {
            const int16_t* from = g_game_frames[g_before].star_flashes[size_t(draw.before)].place;
            const Vec3 start{float(from[0]), float(from[1]), float(from[2])};
            store(start + (vec(place) - start) * g_progress, place);
        }
    }
    const int whole_age = int(std::floor(age));
    const float gray_from = float(star_flash_gray(whole_age)), gray_to = float(star_flash_gray(whole_age + 1));
    const uint32_t gray = uint32_t(std::lround(gray_from + (gray_to - gray_from) * float(age - whole_age))) * 0x10101;
    // At an eighth, a quarter and the whole of the size, each at the turn and a 64th of a turn further
    uint32_t words[6] = {};
    ScreenPoint at[6] = {};
    const bool whole_pixels = exact || g_chipCorners;
    if (whole_pixels) {
        View view = gte_view(camera.turn, camera.place, true);
        if (between) {
            view = frame_view(frame, camera, draw.first, view);
        }
        const int16_t point[3] = {int16_t(std::lround(place[0])), int16_t(std::lround(place[1])),
                                  int16_t(std::lround(place[2]))};
        GtePoint center;
        const int size = render_width(view, camera, point, draw.width, draw.farthest * 4, center, nullptr);
        const uint32_t screen = center.screen;
        if (size == 0 || screen == 0x80008000) {
            return;
        }
        const int lengths[3] = {size >> 3, size >> 2, size};
        for (int k = 0; k < 6; ++k) {
            const ResidualVector heading =
                MakeHeadingVectorXZ(int16_t(std::lround(turn) + (k & 1) * 64), int16_t(lengths[k >> 1]));
            words[k] = screen_word(int16_t(screen) + heading.x, int16_t(screen >> 16) + heading.z);
        }
    } else {
        float camera_turn[9], camera_place[3], in_front[3];
        frame_camera_of(frame, camera, draw.first, moving, camera_turn, camera_place);
        const float scale = float(1 << camera.map_scale_shift);
        store(apply(camera_turn, vec(place) * scale) + vec(camera_place), in_front);
        const ScreenPoint middle = gte_screen(camera, in_front);
        const float size = float(draw.width) * gte_scale(float(camera.h), in_front[2]) * scale;
        if (in_front[2] > float(draw.farthest * 4) || in_front[2] < kNearestDepth || !on_screen(middle.x, middle.y) ||
            size <= 0) {
            return;
        }
        const float lengths[3] = {size / 8, size / 4, size};
        for (int k = 0; k < 6; ++k) {
            const float step = float(std::fmod(turn + (k & 1) * 64 + 2048, 4096.0) / 64);
            const float reach = lengths[k >> 1] / 4096;
            at[k] = {middle.x + sine_at(step) * reach, middle.y + cosine_at(step) * reach};
        }
    }
    new_shape(shapes, -1, item, 1).packet[1] = _get_mode(1, 1, 0x3E);
    const int corners[2][4] = {{2, 3, 4, 5}, {0, 1, 2, 3}};
    for (int s = 0; s < 2; ++s) {
        Shape& shape = new_shape(shapes, -1, item, 8);
        uint32_t* p = shape.packet;
        shape.floats = !whole_pixels;
        for (int i = 0; i < 4; ++i) {
            const int k = corners[s][i];
            p[1 + 2 * i] = (k >> 1) == 1 ? gray : 0;
            if (whole_pixels) {
                p[2 + 2 * i] = words[k];
            } else {
                shape.x[i] = at[k].x;
                shape.y[i] = at[k].y;
            }
        }
        p[1] |= (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
    }
}

// The tail of a glow stuck to something (AttachedGlow_DrawTrail), two shapes between each pair of its last places on
// the screen. Between game frames its newest place is the glow's in the frame and the older ones go between the game
// frames'.
void make_glow_trail_item(const GameFrame& frame, const GlowTrailDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    const bool between = !exact && moving;
    const bool whole_pixels = exact || g_chipCorners;
    float x[4], y[4];
    for (int i = 0; i < 4; ++i) {
        x[i] = float(int16_t(draw.trail[i]));
        y[i] = float(int16_t(draw.trail[i] >> 16));
    }
    float reach = float(draw.reach);
    if (between) {
        float place[3] = {float(draw.place[0]), float(draw.place[1]), float(draw.place[2])};
        if (draw.before >= 0) {
            const GlowTrailDraw& earlier = g_game_frames[g_before].glow_trails[size_t(draw.before)];
            const Vec3 start{float(earlier.place[0]), float(earlier.place[1]), float(earlier.place[2])};
            store(start + (vec(place) - start) * g_progress, place);
            for (int i = 1; i < 4; ++i) {
                x[i] += (float(int16_t(earlier.trail[i])) - x[i]) * (1 - g_progress);
                y[i] += (float(int16_t(earlier.trail[i] >> 16)) - y[i]) * (1 - g_progress);
            }
        }
        if (whole_pixels) {
            const View view = frame_view(frame, camera, draw.first, gte_view(camera.turn, camera.place, true));
            const int16_t point[3] = {int16_t(std::lround(place[0])), int16_t(std::lround(place[1])),
                                      int16_t(std::lround(place[2]))};
            GtePoint center;
            reach = float(render_width(view, camera, point, draw.width, draw.farthest * 4, center, nullptr));
            const uint32_t screen = center.screen;
            x[0] = float(int16_t(screen));
            y[0] = float(int16_t(screen >> 16));
            for (int i = 1; i < 4; ++i) {
                x[i] = std::round(x[i]);
                y[i] = std::round(y[i]);
            }
        } else {
            float camera_turn[9], camera_place[3], in_front[3];
            frame_camera_of(frame, camera, draw.first, moving, camera_turn, camera_place);
            const float scale = float(1 << camera.map_scale_shift);
            store(apply(camera_turn, vec(place) * scale) + vec(camera_place), in_front);
            const ScreenPoint middle = gte_screen(camera, in_front);
            x[0] = middle.x;
            y[0] = middle.y;
            reach = float(draw.width) * gte_scale(float(camera.h), in_front[2]) * scale;
        }
        if (reach <= 0) {
            return;
        }
    }
    auto put = [&](Shape& shape, int k, float px, float py) {
        if (whole_pixels) {
            shape.packet[2 + 2 * k] = screen_word(int(px), int(py));
        } else {
            shape.x[k] = px;
            shape.y[k] = py;
        }
    };
    // The newest pair is made first, since the shapes at a place draw last made first
    for (int i = 0; i <= draw.steps - 2; ++i) {
        const uint32_t color = draw.color * uint32_t((3 - i) << 2) * 4;
        const uint32_t tail = draw.color * uint32_t((2 - i) << 2) * 4;
        // Across the tail, the game's sy and sx
        float across_x, across_y;
        if (whole_pixels) {
            const int16_t dx = int16_t(int(x[i]) - int(x[i + 1])), dy = int16_t(int(y[i]) - int(y[i + 1]));
            int length = int(SquareRoot0(dx * dx + dy * dy));
            if (length == 0) {
                length = 1;
            }
            const int scale = int32_t(uint32_t(int(reach)) << 10) / length;
            across_x = float(int16_t(int16_t(int32_t(uint32_t(dy) * uint32_t(scale) + 0x600u) >> 10) - 1));
            across_y = float(int16_t(int16_t(int32_t(uint32_t(dx) * uint32_t(scale) + 0x600u) >> 10) - 1));
        } else {
            const float dx = x[i] - x[i + 1], dy = y[i] - y[i + 1];
            const float length = std::max(std::hypot(dx, dy), 1.0f);
            across_x = dy * reach / length;
            across_y = dx * reach / length;
        }
        Shape& second = new_shape(shapes, -1, item, 8);
        second.floats = !whole_pixels;
        second.packet[1] = color * 2 | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
        second.packet[3] = color;
        second.packet[5] = tail * 2;
        second.packet[7] = tail;
        put(second, 0, x[i], y[i]);
        put(second, 1, x[i] + across_x, y[i] + across_y);
        put(second, 2, x[i + 1], y[i + 1]);
        put(second, 3, x[i + 1] + across_x, y[i + 1] + across_y);
        Shape& first = new_shape(shapes, -1, item, 8);
        first.floats = !whole_pixels;
        first.packet[1] = color | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
        first.packet[3] = color * 2;
        first.packet[5] = tail;
        first.packet[7] = tail * 2;
        put(first, 0, x[i] - across_x, y[i] - across_y);
        put(first, 1, x[i], y[i]);
        put(first, 2, x[i + 1] - across_x, y[i + 1] - across_y);
        put(first, 3, x[i + 1], y[i + 1]);
    }
    if (draw.steps >= 2) {
        new_shape(shapes, -1, item, 1).packet[1] = game_display::kDrawingMode | kDither | kAddBlend;
    }
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIStormBand(const void* scroll_keeper, const void* model, int scroll, int rightward, int texture_mask,
                      const void* first)
{
    using namespace frame_interpolation;
    StormBandDraw& draw = begin_draw(g_game_frames[g_building].storm_bands, scroll_keeper);
    draw.generation = generation_of(model);
    draw.first = static_cast<const uint8_t*>(first);
    draw.scroll = int16_t(scroll);
    draw.rightward = rightward != 0;
    draw.texture_mask = uint8_t(texture_mask);
}

void EndFIStormBand(const void* end)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    frame.points_skipped = false;
    if (StormBandDraw* draw = drawing(frame.storm_bands)) {
        draw->end = static_cast<const uint8_t*>(end);
        add_item(frame, ItemKind::kStormBand, frame.storm_bands.size() - 1, nullptr, draw->first, draw->end, -1,
                 true);
    }
}

void BeginFIWeather(const void* weather)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    WeatherDraw& draw = begin_draw(frame.weathers, weather);
    draw.first_particle = frame.weather_particles.size();
    draw.extra_width = g_screenExtraWidth;
}

void FIWeatherParticleStarted(void)
{
    frame_interpolation::g_weather_particle_started = true;
}

void AddFIWeatherParticle(int index, const int16_t* particle)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (WeatherDraw* draw = drawing(frame.weathers)) {
        frame.weather_particles.push_back(
            WeatherParticle{index, particle[0], particle[1], particle[2], g_weather_particle_started});
        ++draw->particles;
    }
    g_weather_particle_started = false;
}

void EndFIWeather(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].weathers, ItemKind::kWeather);
}

void BeginFISnowstorm(const void* overlay, int x, int y, int amp, int middle_shade, int variant, int place)
{
    using namespace frame_interpolation;
    SnowstormDraw& draw = begin_draw(g_game_frames[g_building].snowstorms, overlay);
    draw.x = x;
    draw.y = y;
    draw.amp = amp;
    draw.middle_shade = middle_shade;
    draw.mirror_u = (variant & 1) != 0;
    draw.mirror_v = (variant & 2) != 0;
    draw.place = place;
    draw.extra_width = g_screenExtraWidth;
}

void EndFISnowstorm(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].snowstorms, ItemKind::kSnowstorm);
}

void BeginFIRingColumn(const void* unit, int ring_height, int first_height)
{
    using namespace frame_interpolation;
    RingColumnDraw& draw = begin_draw(g_game_frames[g_building].ring_columns, unit);
    draw.ring_height = ring_height;
    draw.first_height = first_height;
    draw.frame_counter = g_frameCounter;
    draw.farthest = g_drawDistance;
}

void EndFIRingColumn(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].ring_columns, ItemKind::kRingColumn);
}

void BeginFIStarFlash(const void* unit, const short* point)
{
    using namespace frame_interpolation;
    StarFlashDraw& draw = begin_draw(g_game_frames[g_building].star_flashes, unit);
    std::copy_n(point, 3, draw.place);
    const StarFlashData& data = *g_starFlashData;
    draw.width = data.fields.size;
    draw.turn = data.fields.spinAngle;
    draw.drift = data.fields.spinSpeed;
    draw.age = data.fields.frameCount;
    draw.farthest = g_pointDrawDistance;
}

void EndFIStarFlash(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].star_flashes, ItemKind::kStarFlash);
}

void FIGlowTrail(const void* unit, const short* place, int width, int reach, const void* trail, int steps,
                 unsigned color, const void* end)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    GlowTrailDraw& draw = begin_draw(frame.glow_trails, unit);
    std::copy_n(place, 3, draw.place);
    draw.width = width;
    draw.reach = reach;
    draw.farthest = g_pointDrawDistance;
    std::memcpy(draw.trail, trail, sizeof(draw.trail));
    draw.steps = steps;
    draw.color = color;
    // With one place on the trail the game links nothing, and the next drawer writes over its drawing mode
    end_draw(frame.glow_trails, ItemKind::kGlowTrail, steps >= 2 ? end : draw.first);
}

}  // extern "C"
