#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

namespace {

// The packet code in the top byte stays as it is
uint32_t faded(uint32_t color, float fade)
{
    if (fade >= 1) {
        return color;
    }
    uint32_t out = color & 0xFF000000;
    for (int byte = 0; byte < 24; byte += 8) {
        out |= uint32_t(std::lround(float((color >> byte) & 0xFF) * fade)) << byte;
    }
    return out;
}

}  // namespace

// Sera's teleport flash (DrawRandomParticleQuads). `fade` dims it as one burst fades out and the next fades in.
// Rays are made top quad first, since the shapes at a place draw last made first.
void make_ray_burst(const RayBurstDraw& draw, const View& view, const int16_t* place, const BurstRay* rays,
                    size_t count, uint32_t brightness, float fade, bool exact, int item, std::vector<Shape>& shapes)
{
    MATRIX still{};
    still.rotation[0][0] = still.rotation[1][1] = still.rotation[2][2] = 0x1000;
    const View burst_view = object_in_view(view, still, place);
    const int shift = 12 - draw.camera.map_scale_shift;
    const uint32_t mask = brightness | (brightness << 8 | brightness) << 8;
    GtePoint last{};
    auto at = [&](unsigned angle, int radius, int16_t height) {
        const int16_t corner[3] = {int16_t((rcossin_tbl[(angle & 0xFFF) * 2 + 1] * radius) >> shift), height,
                                   int16_t((rcossin_tbl[(angle & 0xFFF) * 2] * radius) >> shift)};
        int32_t in_front[3];
        gte_point(burst_view, corner, in_front);
        last = gte_project(draw.camera, in_front);
        return last;
    };
    for (size_t i = 0; i < count; ++i) {
        const BurstRay& ray = rays[i];
        const GtePoint bottom_start = at(ray.start, 128, 0), bottom_end = at(ray.end, 128, 0);
        const uint32_t color = faded(ray.color & mask, fade);
        const GtePoint middle_start = at(ray.start, 160, ray.height), middle_end = at(ray.end, 160, ray.height);
        const int16_t top = int16_t(ray.height << 1);
        const GtePoint top_start = at(ray.start, 192, top), top_end = at(ray.end, 192, top);
        const int depth = std::max(int(last.depth >> 2), 1);
        Shape& upper = new_shape(shapes, depth, item, 8);
        uint32_t* p = upper.packet;
        p[1] = p[3] = color | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
        p[2] = middle_start.screen;
        p[4] = middle_end.screen;
        p[5] = p[7] = 0;
        p[6] = top_start.screen;
        p[8] = top_end.screen;
        float_corners(upper, exact, std::array{middle_start, middle_end, top_start, top_end});
        Shape& lower = new_shape(shapes, depth, item, 8);
        p = lower.packet;
        p[1] = p[3] = (color | 0x1D000000) << 1;
        p[2] = bottom_start.screen;
        p[4] = bottom_end.screen;
        p[5] = p[7] = color;
        p[6] = middle_start.screen;
        p[8] = middle_end.screen;
        float_corners(lower, exact, std::array{bottom_start, bottom_end, middle_start, middle_end});
        new_shape(shapes, depth, item, 1).packet[1] = game_display::kDrawingMode | kDither | kAddBlend;
    }
}

// Its rays are new each frame, so the frame before's fade out as the frame drawn's fade in
void make_ray_burst_item(const GameFrame& frame, const RayBurstDraw& draw, bool exact, bool moving, int item,
                         std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    const BurstRay* rays = frame.burst_rays.data() + draw.first_ray;
    if (exact || !moving) {
        make_ray_burst(draw, view, draw.place, rays, draw.rays, draw.brightness, 1, exact, item, shapes);
        return;
    }
    view = frame_view(frame, draw.camera, draw.first, view);
    int16_t place[4] = {draw.place[0], draw.place[1], draw.place[2], 0};
    if (draw.before < 0) {
        make_ray_burst(draw, view, place, rays, draw.rays, draw.brightness, 1, exact, item, shapes);
        return;
    }
    const GameFrame& earlier_frame = g_game_frames[g_before];
    const RayBurstDraw& earlier = earlier_frame.ray_bursts[size_t(draw.before)];
    for (int i = 0; i < 3; ++i) {
        place[i] = int16_t(go_between(earlier.place[i], draw.place[i]));
    }
    make_ray_burst(draw, view, place, earlier_frame.burst_rays.data() + earlier.first_ray, earlier.rays,
                   earlier.brightness, 1 - g_progress, exact, item, shapes);
    make_ray_burst(draw, view, place, rays, draw.rays, draw.brightness, g_progress, exact, item, shapes);
}

// A blast ring (UpdateBlastRing), with its bands made quad first since the shapes at a place draw last made first.
void make_blast_ring(const BlastRingDraw& draw, const View& view, const int16_t* place, int radius, int height,
                     uint32_t color, bool exact, int item, std::vector<Shape>& shapes)
{
    const int x = place[0], y = place[1], z = place[2];
    GteProjector chip(view, draw.camera);
    int16_t top[3] = {int16_t((g_cosTable64[0] * radius >> 12) + x), 0, int16_t((g_sinTable64[0] * radius >> 12) + z)};
    int16_t bottom[3] = {top[0], int16_t(y), top[2]};
    for (int band = 0; band < draw.bands; ++band) {
        const int step = draw.steps[band];
        const int16_t band_top = int16_t(draw.downward ? height - (height >> step) + y : y - (height >> step) - height);
        const int at = -band * 4 + 60;
        const int16_t next_top[3] = {int16_t(x + (g_cosTable64[at] * radius >> 12)), band_top,
                                     int16_t(z + (g_sinTable64[at] * radius >> 12))};
        const int16_t next_bottom[3] = {next_top[0], int16_t(y), next_top[2]};
        top[1] = band_top;
        const GtePoint corners[4] = {chip.project(top), chip.project(bottom), chip.project(next_top),
                                      chip.project(next_bottom)};
        // UpdateBlastRing works out the average and then stores the last corner's distance (GTE STSZOTZ)
        const int depth = chip.depths[3] >> 2;
        Shape& shape = new_shape(shapes, depth, item, 8);
        uint32_t* p = shape.packet;
        p[1] = (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
        p[2] = corners[0].screen;
        p[3] = color;
        p[4] = corners[1].screen;
        p[5] = 0;
        p[6] = corners[2].screen;
        p[7] = color;
        p[8] = corners[3].screen;
        float_corners(shape, exact, corners);
        new_shape(shapes, depth, item, 1).packet[1] = game_display::kDrawingMode | kDither | kAddBlend;
        std::copy_n(next_top, 3, top);
        std::copy_n(next_bottom, 3, bottom);
    }
}

// Its bands keep the heights the game picked for the frame drawn
void make_blast_ring_item(const GameFrame& frame, const BlastRingDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t place[4] = {draw.place[0], draw.place[1], draw.place[2], 0};
    int radius = draw.radius, height = draw.height;
    uint32_t color = draw.color;
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const BlastRingDraw& earlier = g_game_frames[g_before].blast_rings[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                place[i] = int16_t(go_between(earlier.place[i], draw.place[i]));
            }
            radius = go_between(earlier.radius, draw.radius);
            height = go_between(earlier.height, draw.height);
            color = color_between(earlier.color, draw.color);
        }
    }
    make_blast_ring(draw, view, place, radius, height, color, exact, item, shapes);
}

// Sera's teleport light (SeraTeleportLight), its circle going round between the table's angles in 4096ths of a turn.
void make_teleport_light(const TeleportLightDraw& draw, const View& view, const int16_t* place, int length,
                         const uint32_t* colors, double counter, bool exact, int item, std::vector<Shape>& shapes)
{
    GteProjector chip(view, draw.camera);
    const double turn = std::fmod(counter, 32.0);
    auto circle_point = [&](int strip, int16_t* near_point, int16_t* far_point) {
        const int at = int(std::lround((turn + strip) * 128)) & 0xFFF;
        near_point[0] = int16_t((rcossin_tbl[at * 2] * 320 >> 12) + place[0]);
        near_point[1] = place[1];
        near_point[2] = int16_t((rcossin_tbl[at * 2 + 1] * -320 >> 12) + place[2]);
        SVECTOR angles = {draw.pitch, int16_t(int(std::lround((16 - strip - turn) * 128)) & 0xFFF), 0, 0};
        MATRIX matrix{};
        matrix.rotation[0][0] = matrix.rotation[1][1] = matrix.rotation[2][2] = 0x1000;
        RotMatrixYXZ(&angles, &matrix);
        const int32_t local[3] = {0, 0, int32_t(uint32_t(-length) << 12)};
        int32_t moved[3];
        apply_matrix_lv(matrix, local, moved);
        for (int i = 0; i < 3; ++i) {
            far_point[i] = int16_t(near_point[i] + int16_t(moved[i] >> 16));
        }
    };
    const uint32_t mode = _get_mode(1, 1, 0x3E);
    int16_t near_point[3], far_point[3];
    circle_point(0, near_point, far_point);
    GtePoint near_corner = chip.project(near_point), far_corner = chip.project(far_point);
    for (int strip = 0; strip < 32; ++strip) {
        circle_point(strip + 1, near_point, far_point);
        const GtePoint next_near = chip.project(near_point), next_far = chip.project(far_point);
        const int at = chip.average_place();
        if (at >= 1 && at <= draw.farthest) {
            Shape& shape = new_shape(shapes, at, item, 8);
            uint32_t* p = shape.packet;
            p[1] = colors[strip & 7] | (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24;
            p[2] = near_corner.screen;
            p[3] = 0;
            p[4] = far_corner.screen;
            p[5] = colors[(strip + 1) & 7];
            p[6] = next_near.screen;
            p[7] = 0;
            p[8] = next_far.screen;
            float_corners(shape, exact, std::array{near_corner, far_corner, next_near, next_far});
            new_shape(shapes, at, item, 1).packet[1] = mode;
        }
        near_corner = next_near;
        far_corner = next_far;
    }
}

void make_teleport_light_item(const GameFrame& frame, const TeleportLightDraw& draw, bool exact, bool moving, int item,
                              std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t place[4] = {draw.place[0], draw.place[1], draw.place[2], 0};
    int length = draw.length;
    uint32_t colors[8];
    std::copy_n(draw.colors, 8, colors);
    double counter = draw.frame_counter;
    if (!exact && moving) {
        counter += double(g_progress) - 1;
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const TeleportLightDraw& earlier = g_game_frames[g_before].teleport_lights[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                place[i] = int16_t(go_between(earlier.place[i], draw.place[i]));
            }
            length = go_between(earlier.length, draw.length);
            for (int i = 0; i < 8; ++i) {
                colors[i] = color_between(earlier.colors[i], draw.colors[i]);
            }
        }
    }
    make_teleport_light(draw, view, place, length, colors, counter, exact, item, shapes);
}

// A third of a turn, as the game rounds it
constexpr int kSeraFinsApart = 1365;

// Sera's laser beam as SeraLaserBeam_DrawBeam draws it, 3 turning fins and a sliding ring for every 128 units
void make_sera_laser_beam(const SeraLaserBeamDraw& draw, const View& view, const int16_t* place, const int16_t* turn,
                          float size, float segments, double fin_angle, double ring_step, bool exact, int item,
                          std::vector<Shape>& shapes)
{
    const View beam_view = turned_in_view(view, turn, place);
    GteProjector chip(beam_view, draw.camera);
    // Rounded down, as the game's shift rounds
    const double shift = double(1 << (12 - draw.camera.map_scale_shift));
    auto out = [shift](float radius, double angle, int cosine) {
        return int16_t(std::floor(double(radius) * double(table_at(float(angle), cosine)) / shift));
    };
    const float fin_radius = size + 4, ring_radius = size * 4 + 8;
    for (int i = 0; i < int(std::ceil(segments)); ++i) {
        const int16_t near_z = int16_t(i * 128);
        const int16_t far_z = int16_t(std::lround((float(i) + std::min(segments - float(i), 1.0f)) * 128));
        const size_t first = shapes.size();
        const int16_t axis[2][3] = {{0, 0, far_z}, {0, 0, near_z}};
        const GtePoint axis_far = chip.project(axis[0]), axis_near = chip.project(axis[1]);
        chip.project(axis[0]);
        const int at = std::max(average_three(chip), 1);
        new_shape(shapes, at, item, 1).packet[1] = game_display::kDrawingMode | kDither | kAddBlend;
        for (int j = 0; j < 3; ++j) {
            const double angle = fin_angle + j * kSeraFinsApart;
            const int16_t x = out(fin_radius, angle, 1), y = out(fin_radius, angle, 0);
            const int16_t rim[2][3] = {{x, y, far_z}, {x, y, near_z}};
            const GtePoint rim_far = chip.project(rim[0]), rim_near = chip.project(rim[1]);
            Shape& fin = new_shape(shapes, at, item, 8);
            uint32_t* p = fin.packet;
            p[1] = p[3] = 0x3AFFFF00;
            p[2] = axis_near.screen;
            p[4] = axis_far.screen;
            p[5] = p[7] = 0;
            p[6] = rim_near.screen;
            p[8] = rim_far.screen;
            float_corners(fin, exact, std::array{axis_near, axis_far, rim_near, rim_far});
        }
        // Between frames a piece still growing shows its ring only once the ring lies on it
        const int16_t ring_z = int16_t(std::lround(i * 128 + ring_step));
        for (int j = 0; j < 6 && ring_z <= far_z; ++j) {
            const int from = g_seraLaserBeamRingAngles[j], to = g_seraLaserBeamRingAngles[j + 1];
            const int16_t corners[3][3] = {{out(ring_radius, from, 1), out(ring_radius, from, 0), ring_z},
                                           {out(ring_radius, to, 1), out(ring_radius, to, 0), ring_z},
                                           {0, 0, ring_z}};
            const GtePoint a = chip.project(corners[0]), b = chip.project(corners[1]);
            const GtePoint middle = chip.project(corners[2]);
            Shape& piece = new_shape(shapes, at, item, 6);
            uint32_t* p = piece.packet;
            p[1] = p[3] = (kPolygon | kShaded | kSeeThrough) << 24;
            p[2] = a.screen;
            p[4] = b.screen;
            p[5] = 0xFF3000;
            p[6] = middle.screen;
            float_corners(piece, exact, std::array{a, b, middle});
        }
        // Shapes at one place draw last made first, so a piece's go in reverse to keep the game's order
        std::reverse(shapes.begin() + std::ptrdiff_t(first), shapes.end());
    }
}

// The fins' angle in 4096ths of a turn, a fifth of a third of a turn less each frame
int sera_beam_fin_angle(uint16_t frame_counter)
{
    return ((frame_counter << 6) % 5) * (kSeraFinsApart / 5);
}

void make_sera_laser_beam_item(const GameFrame& frame, const SeraLaserBeamDraw& draw, bool exact, bool moving, int item,
                               std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t place[4], turn[4];
    std::copy_n(draw.place, 4, place);
    std::copy_n(draw.turn, 4, turn);
    float size = float(draw.size), segments = float(draw.segments);
    double fin_angle = sera_beam_fin_angle(draw.frame_counter);
    double ring_step = draw.frame_counter * 32 & 0x7F;
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        const double counter = double(draw.frame_counter) + double(g_progress) - 1;
        ring_step = 32 * counter - 128 * std::floor(32 * counter / 128);
        // The fins look the same every third of a turn, so they turn the short way within it
        int way = int(fin_angle) - sera_beam_fin_angle(uint16_t(draw.frame_counter - 1));
        if (way > kSeraFinsApart / 2) {
            way -= kSeraFinsApart;
        } else if (way < -kSeraFinsApart / 2) {
            way += kSeraFinsApart;
        }
        fin_angle -= way * double(1 - g_progress);
        if (draw.before >= 0) {
            const SeraLaserBeamDraw& earlier = g_game_frames[g_before].sera_laser_beams[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                place[i] = int16_t(go_between(earlier.place[i], draw.place[i]));
                turn[i] = angle_between(earlier.turn[i], draw.turn[i]);
            }
            size = float(earlier.size) + float(draw.size - earlier.size) * g_progress;
            segments = float(earlier.segments) + float(draw.segments - earlier.segments) * g_progress;
        }
    }
    make_sera_laser_beam(draw, view, place, turn, size, segments, fin_angle, ring_step, exact, item, shapes);
}

// The upper 4 bands fade toward the top, all of them once under 8 frames are left
void shockwave_band_grays(const GroundShockwaveDraw& draw, int time_left, uint32_t band, uint32_t& bottom,
                          uint32_t& top)
{
    const uint32_t fade = uint32_t(time_left), brightness = draw.brightness;
    if (time_left < 8) {
        if (band >= 4) {
            bottom = ((256 - (band << 5)) * fade >> 3) * brightness >> 8;
            top = ((224 - (band << 5)) * fade >> 3) * brightness >> 8;
        } else {
            top = bottom = brightness * ((fade << 7) >> 3) >> 8;
        }
    } else if (band >= 4) {
        bottom = (256 - (band << 5)) * brightness >> 8;
        top = (224 - (band << 5)) * brightness >> 8;
    } else {
        bottom = top = (brightness << 7) >> 8;
    }
}

// A ground shockwave (DrawGroundShockwave), its texture scrolling by fractions of a row as exact texture places.
void make_ground_shockwave(const GroundShockwaveDraw& draw, const View& view, const int16_t* place, int radius,
                           const uint32_t* bottoms, const uint32_t* tops, double counter, bool exact, int item,
                           std::vector<Shape>& shapes)
{
    const int scale = draw.camera.map_scale_shift;
    const int16_t middle[3] = {int16_t(place[0] << scale), int16_t(place[1] << scale), int16_t(place[2] << scale)};
    int32_t in_front[3];
    gte_point(view, middle, in_front);
    if (in_front[2] > draw.farthest * 4 || in_front[2] < kNearestDepth) {
        return;
    }
    const uint32_t center = gte_project(draw.camera, in_front).screen;
    if (!on_screen(center)) {
        return;
    }
    GteProjector chip(view, draw.camera);
    const int shift = 12 - scale;
    auto ring_point = [&](int angle, uint32_t band, int16_t* point) {
        point[0] = int16_t((g_cosTable64[angle] * radius >> shift) + middle[0]);
        point[1] = int16_t(uint32_t(middle[1]) - (uint32_t(draw.band_height) * band << scale));
        point[2] = int16_t((g_sinTable64[angle] * radius >> shift) + middle[2]);
    };
    const double whole = std::floor(counter);
    const bool in_between = counter != whole;
    for (uint32_t band = 0; band < 8; ++band) {
        const uint32_t bottom_color = bottoms[band] | bottoms[band] << 8 | bottoms[band] << 16;
        const uint32_t top_color = tops[band] | tops[band] << 8 | tops[band] << 16;
        int16_t point[3];
        ring_point(0, band, point);
        GtePoint bottom_corner = chip.project(point);
        ring_point(0, band + 1, point);
        GtePoint top_corner = chip.project(point);
        const uint32_t start = (uint32_t(int(draw.scroll_speed) * int(uint16_t(whole))) - (band << 5) + 64) % 96;
        const uint32_t end = start + 31;
        double top_row = start + draw.scroll_speed * (counter - whole);
        if (top_row >= 96) {
            top_row -= 96;
        }
        for (int piece = 0; piece < 16; ++piece) {
            const int angle = ((piece + 1) << 2) & 0x3F;
            ring_point(angle, band, point);
            const GtePoint next_bottom = chip.project(point);
            ring_point(angle, band + 1, point);
            const GtePoint next_top = chip.project(point);
            Shape& shape = new_shape(shapes, std::max(chip.average_place(), 1), item, 12);
            uint32_t* p = shape.packet;
            p[1] = bottom_color | (kPolygon | kFourCorners | kShaded | kTextured | kSeeThrough) << 24;
            p[2] = bottom_corner.screen;
            p[3] = (uint32_t(draw.palette) << 8 | end) << 8 | 0xC0;
            p[4] = top_color;
            p[5] = top_corner.screen;
            p[6] = (uint32_t(draw.texture_page) << 8 | start) << 8 | 0xC0;
            p[7] = bottom_color | (kPolygon | kFourCorners | kShaded | kTextured | kSeeThrough) << 24;
            p[8] = next_bottom.screen;
            p[9] = end << 8 | 0xDF;
            p[10] = top_color;
            p[11] = next_top.screen;
            p[12] = start << 8 | 0xDF;
            float_corners(shape, exact, std::array{bottom_corner, top_corner, next_bottom, next_top});
            if (in_between) {
                const float top_v = float(top_row), bottom_v = float(top_row + 31);
                const TextureCoordinates places[4] = {{0xC0, bottom_v}, {0xC0, top_v}, {0xDF, bottom_v}, {0xDF, top_v}};
                std::copy_n(places, 4, shape.texture);
                shape.exact_texture = true;
            }
            bottom_corner = next_bottom;
            top_corner = next_top;
        }
    }
}

void make_ground_shockwave_item(const GameFrame& frame, const GroundShockwaveDraw& draw, bool exact, bool moving,
                                int item, std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    int16_t place[4] = {draw.place[0], draw.place[1], draw.place[2], 0};
    int radius = draw.radius;
    uint32_t bottoms[8], tops[8];
    for (uint32_t band = 0; band < 8; ++band) {
        shockwave_band_grays(draw, draw.time_left, band, bottoms[band], tops[band]);
    }
    double counter = draw.frame_counter;
    if (!exact && moving) {
        counter += double(g_progress) - 1;
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const GroundShockwaveDraw& earlier = g_game_frames[g_before].ground_shockwaves[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                place[i] = int16_t(go_between(earlier.place[i], draw.place[i]));
            }
            radius = go_between(earlier.radius, draw.radius);
            for (uint32_t band = 0; band < 8; ++band) {
                uint32_t bottom = 0, top = 0;
                shockwave_band_grays(earlier, earlier.time_left, band, bottom, top);
                bottoms[band] = uint32_t(go_between(int(bottom), int(bottoms[band])));
                tops[band] = uint32_t(go_between(int(top), int(tops[band])));
            }
        }
    }
    make_ground_shockwave(draw, view, place, radius, bottoms, tops, counter, exact, item, shapes);
}

namespace {

// How far the right part reads from, since the frame is wider than a texture page
constexpr int kRightPartShift = kFrameWidth - kTexturePageSize;
constexpr int kLastColumn = kTexturePageSize - 1, kLastRow = kFrameHeight - 1;
constexpr int kNearestDistance = 192;
constexpr int kRingCount = 10, kPiecesPerRing = 16;
constexpr int kAnglesPerCircle = 64, kAnglesPerPiece = kAnglesPerCircle / kPiecesPerRing;
// Fixed-point shifts of the sine and cosine tables, and of a ring's two sizes in 1024ths and 4096ths
constexpr int kTableShift = 12;
constexpr int kRingSizeShift[2] = {10, 12};
// The frame's row in video memory, as the texture page word splits it
constexpr uint32_t kFrameRowLow = 0x100, kFrameRowHigh = 0x200;

}  // namespace

// Sera's black hole as DrawSeraBlackHole draws it. Texture places stay within the frame, and a piece reading only past
// an edge is left out.
void make_black_hole(const BlackHoleDraw& draw, const View& view, const double* place, double start, double height,
                     bool exact, int item, std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    double in_front[3];
    if (exact) {
        const int16_t point[3] = {int16_t(place[0]), int16_t(place[1]), int16_t(place[2])};
        int32_t whole[3];
        gte_point(view, point, whole);
        std::copy_n(whole, 3, in_front);
    } else {
        for (int i = 0; i < 3; ++i) {
            const float* row = view.turn + 3 * i;
            in_front[i] = row[0] * place[0] + row[1] * place[1] + row[2] * place[2] + view.place[i];
        }
    }
    if (in_front[2] > draw.farthest || in_front[2] < kNearestDistance) {
        return;
    }
    // The middle, and the heights of the band's start (0), its end (1) and the hole (2), at its distance
    double middle[2], heights[3];
    if (exact) {
        const int32_t hole[3] = {int32_t(in_front[0]), int32_t(in_front[1]), int32_t(in_front[2])};
        const uint32_t screen = gte_project(camera, hole).screen;
        middle[0] = int16_t(screen);
        middle[1] = int16_t(screen >> 16);
        const int16_t ys[3] = {int16_t(hole[1] - int(start)), int16_t(hole[1] - int(height) - int(start)),
                               int16_t(hole[1])};
        for (int i = 0; i < 3; ++i) {
            const int32_t point[3] = {int16_t(hole[0]), ys[i], int16_t(hole[2])};
            heights[i] = int16_t(gte_project(camera, point).screen >> 16);
        }
    } else {
        const float hole[3] = {float(in_front[0]), float(in_front[1]), float(in_front[2])};
        const ScreenPoint screen = gte_screen(camera, hole);
        middle[0] = screen.x;
        middle[1] = screen.y;
        const double ys[3] = {in_front[1] - start, in_front[1] - height - start, in_front[1]};
        for (int i = 0; i < 3; ++i) {
            const float point[3] = {hole[0], float(ys[i]), hole[2]};
            heights[i] = gte_screen(camera, point).y;
        }
    }
    if (!on_screen(middle[0], middle[1])) {
        return;
    }
    auto shifted = [&](double value, int shift) {
        const double scaled = value / double(1 << shift);
        return exact ? std::floor(scaled) : scaled;
    };
    auto as_short = [&](double value) { return exact ? double(int16_t(int32_t(value))) : value; };
    const double offset = as_short(heights[2] - heights[0]);
    const double size = as_short(heights[2] - heights[1] - offset);
    // A step's sizes, in 1024ths of the height (0) and in 4096ths (1)
    auto ring_size = [&](int step, int which) {
        return shifted(double(g_seraBlackHoleRing[step * 2 + which]) * size, kRingSizeShift[which]) + offset;
    };
    auto spot = [&](int angle, double radius, double* out) {
        out[0] = as_short(middle[0] + shifted(double(g_cosTable64[angle]) * radius, kTableShift));
        out[1] = as_short(middle[1] + shifted(double(g_sinTable64[angle]) * radius, kTableShift));
    };
    const int first_step = draw.outward ? 0 : kRingCount;
    double drawn = ring_size(first_step, draw.outward ? 0 : 1), read = ring_size(first_step, draw.outward ? 1 : 0);
    for (int ring = kRingCount - 1; ring >= 0; --ring) {
        const double previous_drawn = drawn, previous_read = read;
        const int step = draw.outward ? kRingCount - ring : ring;
        drawn = ring_size(step, draw.outward ? 0 : 1);
        read = ring_size(step, draw.outward ? 1 : 0);
        if (drawn == previous_drawn) {
            continue;
        }
        double old_a[2], old_b[2], at[2];
        spot(0, previous_drawn, old_a);
        spot(0, drawn, old_b);
        // Carried over from the piece before, as the game keeps them. u[0] and u[1] hold the two sizes at the piece's
        // earlier angle, u[2] and u[3] those at its later one.
        double u[4] = {}, v[4] = {};
        spot(0, previous_read, at);
        u[2] = at[0];
        v[2] = at[1];
        spot(0, read, at);
        u[3] = at[0];
        v[3] = at[1];
        int off = 0;
        for (int piece = 1; piece <= kPiecesPerRing; ++piece) {
            if (exact && !draw.wide) {
                const uint32_t both = uint32_t(int32_t(u[3]) + off) << 16 | uint32_t(int32_t(u[2]) + off);
                u[0] = int16_t(both & 0xFFFF);
                u[1] = int16_t(both >> 16);
            } else {
                u[0] = as_short(u[2] + off);
                u[1] = as_short(u[3] + off);
            }
            v[0] = v[2];
            v[1] = v[3];
            const int angle = kAnglesPerCircle - kAnglesPerPiece * piece;
            const double from_a[2] = {old_a[0], old_a[1]}, from_b[2] = {old_b[0], old_b[1]};
            spot(angle, previous_drawn, old_a);
            spot(angle, drawn, old_b);
            off = (exact ? double(int16_t(int32_t(from_a[0]))) : from_a[0]) < kFrameWidth / 2 ? 0 : kRightPartShift;
            if (off) {
                u[0] = as_short(u[0] - kRightPartShift);
                u[1] = as_short(u[1] - kRightPartShift);
            }
            spot(angle, previous_read, at);
            u[2] = as_short(at[0] - off);
            v[2] = at[1];
            spot(angle, read, at);
            u[3] = as_short(at[0] - off);
            v[3] = at[1];
            auto all = [](const double* values, auto&& test) {
                return test(values[0]) && test(values[1]) && test(values[2]) && test(values[3]);
            };
            auto anded = [](const double* values) {
                return int16_t(int32_t(values[0]) & int32_t(values[1]) & int32_t(values[2]) & int32_t(values[3]));
            };
            if (!draw.wide) {
                for (double& value : u) {
                    value = value >= kTexturePageSize ? kLastColumn : value;
                }
                if (exact ? anded(u) == kLastColumn : all(u, [](double value) { return value >= kLastColumn; })) {
                    continue;
                }
            }
            for (double& value : v) {
                value = value >= kFrameHeight ? kLastRow : value;
            }
            if (exact ? anded(v) == kLastRow : all(v, [](double value) { return value >= kLastRow; })) {
                continue;
            }
            if (!draw.wide) {
                for (double& value : u) {
                    value = std::max(value, 0.0);
                }
                if (all(u, [](double value) { return value == 0; })) {
                    continue;
                }
            }
            for (double& value : v) {
                value = std::max(value, 0.0);
            }
            if (all(v, [](double value) { return value == 0; })) {
                continue;
            }
            const uint32_t page = ((draw.frame_page & kFrameRowLow) >> 4) | ((draw.frame_page & kFrameRowHigh) << 2) |
                                  k15BitColors | (off ? texture_page(kRightPartShift, 0) : 0);
            auto texel = [&](int i) { return uint32_t(uint8_t(int32_t(v[i]))) << 8 | uint8_t(int32_t(u[i])); };
            Shape& shape = new_shape(shapes, -1, item, 9);
            uint32_t* p = shape.packet;
            p[1] = (kPolygon | kFourCorners | kTextured) << 24 | COLOR_NEUTRAL;
            p[3] = texel(0);
            p[5] = page << 16 | texel(2);
            p[7] = texel(1);
            p[9] = texel(3);
            const double* const corners[4] = {from_a, old_a, from_b, old_b};
            const double places[4][2] = {{u[0], v[0]}, {u[2], v[2]}, {u[1], v[1]}, {u[3], v[3]}};
            for (int i = 0; i < 4; ++i) {
                if (exact) {
                    p[2 + 2 * i] = uint32_t(int32_t(corners[i][1])) << 16 | uint16_t(int32_t(corners[i][0]));
                } else {
                    shape.x[i] = float(corners[i][0]);
                    shape.y[i] = float(corners[i][1]);
                    shape.texture[i] = {float(places[i][0]), float(places[i][1])};
                }
            }
            shape.floats = shape.exact_texture = !exact;
        }
    }
}

void make_black_hole_item(const GameFrame& frame, const BlackHoleDraw& draw, bool exact, bool moving, int item,
                          std::vector<Shape>& shapes)
{
    double place[3] = {double(draw.place[0]), double(draw.place[1]), double(draw.place[2])};
    if (exact || !moving) {
        make_black_hole(draw, gte_view(draw.camera.turn, draw.camera.place, true), place, draw.start, draw.height,
                        true, item, shapes);
        return;
    }
    View view = gte_view(draw.camera.turn, draw.camera.place, false);
    const int role = packet_role(frame, draw.first);
    const int drawn_with = same_camera(draw.camera, frame.cameras[role])       ? role
                           : same_camera(draw.camera, frame.cameras[1 - role]) ? 1 - role
                                                                               : -1;
    if (drawn_with >= 0 && g_frames[drawn_with].moves) {
        std::memcpy(view.turn, g_frames[drawn_with].turn, sizeof(view.turn));
        std::memcpy(view.place, g_frames[drawn_with].models_place, sizeof(view.place));
    }
    double start = draw.start, height = draw.height;
    if (draw.before >= 0) {
        const BlackHoleDraw& earlier = g_game_frames[g_before].black_holes[size_t(draw.before)];
        const double t = g_progress;
        for (int i = 0; i < 3; ++i) {
            place[i] = earlier.place[i] + (draw.place[i] - earlier.place[i]) * t;
        }
        start = earlier.start + (draw.start - earlier.start) * t;
        height = earlier.height + (draw.height - earlier.height) * t;
    }
    make_black_hole(draw, view, place, start, height, false, item, shapes);
}

namespace {

// Its place is scaled up by the map's scale
struct TongueState {
    float place[3];
    float turn[9];
    float radius, length;
};

// As the chip puts them, or in floats; their distances place the flesh and fog its colors
struct TongueRing {
    uint32_t screen[4] = {};
    float x[4] = {}, y[4] = {};
    float distance[4] = {};
    int32_t depth[4] = {};
};

// The first segment's small ring around its own place, tilted
const int16_t kFirstRing[4][3] = {{0, -32, 16}, {32, 0, 0}, {0, 32, -16}, {-32, 0, 0}};

// RotMatrixYXZ in floats
void turn_yxz(const int16_t* angles, float* m)
{
    constexpr float kStep = float(portable_math::kGameAngleStep);
    const float sx = portable_math::sin(float(angles[0]) * kStep), cx = portable_math::cos(float(angles[0]) * kStep);
    const float sy = portable_math::sin(float(angles[1]) * kStep), cy = portable_math::cos(float(angles[1]) * kStep);
    const float sz = portable_math::sin(float(angles[2]) * kStep), cz = portable_math::cos(float(angles[2]) * kStep);
    m[0] = cy * cz + sy * sx * sz;
    m[1] = sy * sx * cz - cy * sz;
    m[2] = sy * cx;
    m[3] = sz * cx;
    m[4] = cz * cx;
    m[5] = -sx;
    m[6] = cy * sx * sz - sy * cz;
    m[7] = sy * sz + cy * sx * cz;
    m[8] = cy * cx;
}

void own_ring(float radius, float length, Vec3* corners)
{
    corners[0] = {0, -radius, -length};
    corners[1] = {radius, 0, -length};
    corners[2] = {0, radius, -length};
    corners[3] = {-radius, 0, -length};
}

TongueRing ring_exact(const Camera& camera, const View& view, const int16_t (*corners)[3])
{
    TongueRing ring;
    for (int k = 0; k < 4; ++k) {
        int32_t in_front[3];
        gte_point(view, corners[k], in_front);
        const GtePoint point = gte_project(camera, in_front);
        ring.screen[k] = point.screen;
        ring.x[k] = float(int16_t(point.screen));
        ring.y[k] = float(int16_t(point.screen >> 16));
        ring.depth[k] = point.depth;
        ring.distance[k] = float(point.depth);
    }
    return ring;
}

TongueRing ring_smooth(const Camera& camera, const float* camera_turn, const float* camera_place,
                       const TongueState& state, const Vec3* corners)
{
    float turn[9];
    multiply(camera_turn, state.turn, turn);
    const Vec3 place = apply(camera_turn, vec(state.place)) + vec(camera_place);
    TongueRing ring;
    for (int k = 0; k < 4; ++k) {
        const Vec3 in_front = apply(turn, corners[k]) + place;
        float depth = 0;
        const ScreenPoint at = perspective({in_front.x, in_front.y, in_front.z}, camera, depth, g_chipCorners != 0);
        ring.x[k] = at.x;
        ring.y[k] = at.y;
        ring.distance[k] = depth;
        ring.depth[k] = int32_t(depth);
    }
    return ring;
}

// Only the sides of a ring facing the camera (NCLIP) are drawn, and the last segment's ring is closed by a cap
void add_tongue_flesh(const TongueDraw& draw, const TongueRing& ring, const TongueRing& joined, bool exact, int item,
                      std::vector<Shape>& shapes)
{
    uint32_t colors[4];
    for (int k = 0; k < 4; ++k) {
        const int weight = int16_t(std::min(ring.depth[k], 0xFFFF) >> draw.camera.map_scale_shift);
        colors[k] = depth_cue(draw.colors[k], draw.camera.far_color, weight) | (draw.colors[k] & 0xFF000000);
    }
    struct Corner {
        const TongueRing* ring;
        int k;
    };
    auto facing = [](Corner a, Corner b, Corner c) {
        return gte_facing(a.ring->x[a.k], a.ring->y[a.k], b.ring->x[b.k], b.ring->y[b.k], c.ring->x[c.k],
                           c.ring->y[c.k]);
    };
    auto add_quad = [&](int place, const Corner (&corners)[4], const uint32_t (&shades)[4]) {
        if (place <= 0 || place >= draw.farthest) {
            return;
        }
        Shape& shape = new_shape(shapes, place, item, 8);
        shape.floats = !exact;
        for (int n = 0; n < 4; ++n) {
            const Corner& c = corners[n];
            shape.packet[1 + 2 * n] = shades[n] | (n == 0 ? (kPolygon | kFourCorners | kShaded) << 24 : 0u);
            if (exact) {
                shape.packet[2 + 2 * n] = c.ring->screen[c.k];
            } else {
                shape.x[n] = c.ring->x[c.k];
                shape.y[n] = c.ring->y[c.k];
                shape.distance[n] = c.ring->distance[c.k];
            }
        }
    };
    for (int i = 0; i < 4; ++i) {
        const int j = (i + 1) & 3;
        if (facing({&ring, j}, {&ring, i}, {&joined, i}) > 0) {
            add_quad(ring.depth[i] >> 2, {{&ring, i}, {&joined, i}, {&ring, j}, {&joined, j}},
                     {colors[i], colors[i], colors[j], colors[j]});
        }
    }
    if (draw.last_segment && facing({&ring, 0}, {&ring, 1}, {&ring, 2}) > 0) {
        add_quad(ring.depth[0] >> 2, {{&ring, 0}, {&ring, 1}, {&ring, 3}, {&ring, 2}},
                 {colors[0], colors[1], colors[3], colors[2]});
    }
}

void make_tongue_exact(const TongueDraw& draw, int item, std::vector<Shape>& shapes)
{
    MATRIX turn{};
    SVECTOR angles = {draw.turn[0], draw.turn[1], draw.turn[2], 0};
    RotMatrixYXZ(&angles, &turn);
    const View view = object_in_view(gte_view(draw.camera.turn, draw.camera.place, true), turn, draw.place);
    const int16_t radius = int16_t(draw.radius), length = int16_t(-draw.length);
    const int16_t corners[4][3] = {{0, int16_t(-radius), length},
                                   {radius, 0, length},
                                   {0, radius, length},
                                   {int16_t(-radius), 0, length}};
    const TongueRing ring = ring_exact(draw.camera, view, corners);
    TongueRing joined;
    if (draw.first_segment) {
        joined = ring_exact(draw.camera, view, kFirstRing);
    } else {
        for (int k = 0; k < 4; ++k) {
            joined.screen[k] = draw.joined[k];
            joined.x[k] = float(int16_t(draw.joined[k]));
            joined.y[k] = float(int16_t(draw.joined[k] >> 16));
        }
    }
    add_tongue_flesh(draw, ring, joined, true, item, shapes);
}

TongueState tongue_state(const GameFrame& frame, const TongueDraw& draw, bool moving)
{
    TongueState state{};
    for (int k = 0; k < 3; ++k) {
        state.place[k] = float(draw.place[k]);
    }
    turn_yxz(draw.turn, state.turn);
    state.radius = float(draw.radius);
    state.length = float(draw.length);
    if (!moving || draw.before < 0 || frame.cut[1]) {
        return state;
    }
    const TongueDraw& earlier = g_game_frames[g_before].tongues[size_t(draw.before)];
    if (earlier.camera.map_scale_shift != draw.camera.map_scale_shift) {
        return state;
    }
    for (int k = 0; k < 3; ++k) {
        state.place[k] = float(earlier.place[k]) + (state.place[k] - float(earlier.place[k])) * g_progress;
    }
    state.radius = float(earlier.radius) + (state.radius - float(earlier.radius)) * g_progress;
    state.length = float(earlier.length) + (state.length - float(earlier.length)) * g_progress;
    float earlier_turn[9];
    turn_yxz(earlier.turn, earlier_turn);
    to_rotation(slerp(from_rotation(earlier_turn), from_rotation(state.turn), g_progress), state.turn);
    return state;
}

}  // namespace

// A ribbon trail (GeetzWingtipTrail_TrackAndDraw, DrawOwnerTrail). A place off the screen gets a square of no size, as
// ProjectRenderVector leaves it.
void make_ribbon_trail(const RibbonTrailDraw& draw, const View& view, const std::array<int16_t, 3>* points,
                       size_t count, bool exact, int item, std::vector<Shape>& shapes)
{
    struct Square {
        GtePoint middle;
        GtePoint corners[4];  // in the order of the pieces that reach them
    };
    auto square = [&](const std::array<int16_t, 3>& point, int size, Square& out, int16_t& depth) {
        const int reach = render_width(view, draw.camera, point.data(), size, draw.farthest * 4, out.middle, &depth);
        const int x = int16_t(out.middle.screen), y = int16_t(out.middle.screen >> 16);
        out.corners[0] = on_screen_from(out.middle, screen_word(x - reach, y - reach));
        out.corners[1] = on_screen_from(out.middle, screen_word(x + reach + 1, y + reach + 1));
        out.corners[2] = on_screen_from(out.middle, screen_word(x + reach + 1, y - reach));
        out.corners[3] = on_screen_from(out.middle, screen_word(x - reach, y + reach + 1));
        return reach;
    };
    if (count == 0) {
        return;
    }
    Square squares[2];
    int16_t newer_depth = draw.first_depth;
    square(points[0], draw.size_step * 8, squares[0], newer_depth);
    int16_t depth = draw.first_older_depth;
    int side = 0;
    uint32_t lit = 0x3A343434;
    for (size_t j = 1; j < count; ++j) {
        // The game counts the places left down from the trail's count to 2
        const int left = int(count - j + 1);
        side ^= 1;
        const int reach = square(points[j], (16 - (left >> 1)) * draw.size_step, squares[side], depth);
        if (reach != 0 && std::min(newer_depth, depth) >= kNearestDepth && squares[side].middle.screen != 0x80008000u) {
            const Square& now = squares[side];
            const Square& newer = squares[side ^ 1];
            const uint32_t lit_newer = lit + 0x20202;
            // The game's list draws the drawing mode, then the pieces in order
            for (int piece = 3; piece >= 0; --piece) {
                add_trail_piece(shapes, depth, item, exact, piece & 1, now.corners[piece], now.middle, lit,
                                newer.corners[piece], newer.middle, lit_newer);
            }
            uint32_t* mode = new_shape(shapes, depth, item, 2).packet;
            mode[1] = game_display::kDrawingMode | kDither | kAddBlend;
            mode[2] = 0;
        }
        lit -= 0x20202;
        newer_depth = depth;
    }
}

// Each age goes between frames from the next newer age of the frame before, so the trail slides along its own path
void make_ribbon_trail_item(const GameFrame& frame, const RibbonTrailDraw& draw, bool exact, bool moving, int item,
                            std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, true);
    std::vector<std::array<int16_t, 3>> points(frame.ribbon_points.begin() + long(draw.first_point),
                                               frame.ribbon_points.begin() + long(draw.first_point + draw.points));
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const GameFrame& earlier_frame = g_game_frames[g_before];
            const RibbonTrailDraw& earlier = earlier_frame.ribbon_trails[size_t(draw.before)];
            for (size_t j = 0; j < points.size() && j < earlier.points; ++j) {
                const std::array<int16_t, 3>& from = earlier_frame.ribbon_points[earlier.first_point + j];
                std::array<int16_t, 3>& to = points[j];
                for (int i = 0; i < 3; ++i) {
                    to[size_t(i)] = int16_t(go_between(from[size_t(i)], to[size_t(i)]));
                }
            }
        }
    }
    make_ribbon_trail(draw, view, points.data(), points.size(), exact, item, shapes);
}

// A segment and its parent both go between frames so the rings stay joined. A segment whose parent didn't draw
// before it is made as the game drew it.
void make_tongue_item(const GameFrame& frame, const TongueDraw& draw, bool exact, bool moving, int item,
                      std::vector<Shape>& shapes)
{
    const TongueDraw* parent = nullptr;
    for (const TongueDraw& other : frame.tongues) {
        if (&other == &draw) {
            break;
        }
        parent = other.owner == draw.parent ? &other : parent;
    }
    if (exact || (!draw.first_segment && !parent)) {
        make_tongue_exact(draw, item, shapes);
        return;
    }
    float camera_turn[9], camera_place[3];
    frame_camera_of(frame, draw.camera, draw.first, moving, camera_turn, camera_place);
    const TongueState state = tongue_state(frame, draw, moving);
    Vec3 corners[4];
    own_ring(state.radius, state.length, corners);
    const TongueRing ring = ring_smooth(draw.camera, camera_turn, camera_place, state, corners);
    TongueRing joined;
    if (draw.first_segment) {
        for (int k = 0; k < 4; ++k) {
            corners[k] = {float(kFirstRing[k][0]), float(kFirstRing[k][1]), float(kFirstRing[k][2])};
        }
        joined = ring_smooth(draw.camera, camera_turn, camera_place, state, corners);
    } else {
        const TongueState hanging_from = tongue_state(frame, *parent, moving);
        own_ring(hanging_from.radius, hanging_from.length, corners);
        joined = ring_smooth(draw.camera, camera_turn, camera_place, hanging_from, corners);
    }
    add_tongue_flesh(draw, ring, joined, false, item, shapes);
}

namespace {

// A bolt of the charge arcs as the game draws it at random
struct ChargeBolt {
    int16_t turn[3];
    int16_t segments[6][3];
    int reach[6], width[6];
};

// From the random seed bolt j started with
ChargeBolt charge_bolt(const ChargeArcsDraw& arcs, int j)
{
    // The eighth of the ball the bolt points into
    const int eighth = (arcs.phase + j) & 7;
    ChargeBolt bolt{};
    uint32_t seed = next_seed(arcs.seeds[j]);
    bolt.turn[0] = int16_t(((eighth < 4) ? 0 : 2048) - int(seed & 0x3FF) + 1024);
    seed = next_seed(seed);
    bolt.turn[1] = int16_t(((eighth & 3) << 10) - int(seed & 0x1FF) + 768);
    seed = next_seed(seed);
    bolt.turn[2] = int16_t(128 - int(seed & 0xFF));
    const int segment_length = arcs.bolt_length / 7;
    for (int i = 0; i < 6; ++i) {
        seed = next_seed(seed);
        bolt.segments[i][0] = int16_t(((128 - int(seed & 0xFF)) >> (i >> 1)) + bolt.turn[0]);
        seed = next_seed(seed);
        bolt.segments[i][1] = int16_t(((64 - int(seed & 0x7F)) >> (i >> 1)) + bolt.turn[1]);
        seed = next_seed(seed);
        bolt.segments[i][2] = int16_t(((32 - int(seed & 0x3F)) >> (i >> 1)) + bolt.turn[2]);
        bolt.reach[i] = arcs.bolt_length;
        if (i != 5) {
            seed = next_seed(seed);
            bolt.reach[i] = (i + 1) * segment_length - int(seed & 0xF) + 40;
        }
        seed = next_seed(seed);
        bolt.width[i] = int(seed & 7) + 5 + i;
    }
    return bolt;
}

// In whole units as the game has it, and in floats
struct ArcPoint {
    int16_t whole[3];
    float world[3];
};

struct ArcCorner {
    uint32_t screen = 0;
    float x = 0, y = 0, distance = 0;
};

// The charge arcs (UpdateFingeriiChargeArcs), with the bolts of `arcs`. Only the frame drawn's shapes are numbered
// and have the ball, while the frame before's fade out.
void make_charge_arcs(const ChargeArcsDraw& draw, const View& view, bool exact, const float* place,
                      const ChargeArcsDraw& arcs, float fade, bool drawn, uint32_t glow, int ball_radius,
                      uint32_t ball_color, int item, std::vector<Shape>& shapes)
{
    const Camera& camera = draw.camera;
    const int shift = camera.map_scale_shift;
    const float scale = float(1 << shift);
    ArcCorner last_corners[3];
    GteLastPoints chip;
    // The chip's projection (RTPS) of a point in the world
    auto project = [&](const ArcPoint& point) {
        ArcCorner corner;
        GtePoint projected{};
        if (exact) {
            int32_t in_front[3];
            gte_point(view, point.whole, in_front);
            projected = gte_project(camera, in_front);
            corner.screen = projected.screen;
        } else {
            float in_front[3];
            for (int i = 0; i < 3; ++i) {
                const float* row = view.turn + 3 * i;
                in_front[i] =
                    view.place[i] + row[0] * point.world[0] + row[1] * point.world[1] + row[2] * point.world[2];
            }
            const ScreenPoint screen = gte_screen(camera, in_front);
            corner.x = screen.x;
            corner.y = screen.y;
            corner.distance = std::max(in_front[2], float(camera.h) / 2);
            projected.depth = int32_t(std::clamp(in_front[2], 0.0f, 65535.0f));
        }
        chip.push(projected);
        last_corners[0] = last_corners[1];
        last_corners[1] = last_corners[2];
        last_corners[2] = corner;
        return corner;
    };
    // An offset turned by angles (RotMatrixYXZ, then the chip's RT without a place), kept to 16 bits as the game does
    auto turn = [&](const int16_t* angles, int x, int y, int z) {
        ArcPoint out{};
        const int16_t offset[3] = {int16_t(x), int16_t(y), int16_t(z)};
        if (exact) {
            MATRIX matrix{};
            SVECTOR turned = {angles[0], angles[1], angles[2], 0};
            RotMatrixYXZ(&turned, &matrix);
            for (int i = 0; i < 3; ++i) {
                const int16_t* row = matrix.rotation[i];
                const int64_t sum =
                    int64_t(row[0]) * offset[0] + int64_t(row[1]) * offset[1] + int64_t(row[2]) * offset[2];
                out.whole[i] = int16_t(int32_t(sum >> 12));
            }
        } else {
            float matrix[9];
            turn_yxz(angles, matrix);
            for (int i = 0; i < 3; ++i) {
                out.world[i] =
                    matrix[3 * i] * offset[0] + matrix[3 * i + 1] * offset[1] + matrix[3 * i + 2] * offset[2];
            }
        }
        return out;
    };
    // From the unit's place, scaled up by the map's scale
    auto from_place = [&](const ArcPoint& offset) {
        ArcPoint point{};
        for (int i = 0; i < 3; ++i) {
            point.whole[i] = int16_t((int(draw.place[i]) + offset.whole[i]) << shift);
            point.world[i] = (place[i] + offset.world[i]) * scale;
        }
        return point;
    };
    // The ends of a cross's 4 arms, then its middle, `reach` along the turn
    auto cross = [&](const int16_t* angles, int width, int reach, ArcPoint* points) {
        const int arms[5][2] = {{-width, 0}, {0, -width}, {0, width}, {width, 0}, {0, 0}};
        for (int n = 0; n < 5; ++n) {
            points[n] = from_place(turn(angles, arms[n][0], arms[n][1], reach));
        }
    };
    // `source` numbers a shape by its place in the effect, so the frames between game frames take the game's places
    auto add_mode = [&](int depth, uint32_t source) {
        Shape& shape = new_shape(shapes, depth, item, 1);
        shape.packet[1] = game_display::kDrawingMode | kDrawOnDisplay | kDither | kAddBlend | texture_page(896, 256);
        shape.source = drawn ? source : 0;
    };
    auto add_polygon = [&](int depth, uint32_t source, uint32_t code, int count, const ArcCorner* const* corners,
                           const uint32_t* colors) {
        Shape& shape = new_shape(shapes, depth, item, uint32_t(2 * count));
        shape.source = drawn ? source : 0;
        shape.floats = !exact;
        uint32_t* p = shape.packet;
        for (int n = 0; n < count; ++n) {
            p[1 + 2 * n] = colors[n] | (n == 0 ? code : 0u);
            if (exact) {
                p[2 + 2 * n] = corners[n]->screen;
            } else {
                shape.x[n] = corners[n]->x;
                shape.y[n] = corners[n]->y;
                shape.distance[n] = corners[n]->distance;
            }
        }
    };
    auto screen_x = [&](const ArcCorner& corner) { return exact ? int(int16_t(corner.screen)) : whole(corner.x); };
    auto screen_y = [&](const ArcCorner& corner) {
        return exact ? int(int16_t(corner.screen >> 16)) : whole(corner.y);
    };
    for (int j = 0; j < arcs.bolts; ++j) {
        const ChargeBolt bolt = charge_bolt(arcs, j);
        uint32_t color_a = 0x6080C0, color_b = 0x6080C0 - 0x080808;
        ArcCorner p[10];
        ArcPoint start[5];
        cross(bolt.turn, 2, 32, start);
        for (int n = 0; n < 4; ++n) {
            p[n] = project(start[n]);
        }
        int previous_depth = chip.average_place();
        p[4] = project(start[4]);
        ArcPoint tip{};
        bool reached_end = true;
        for (int i = 0; i < 6; ++i) {
            ArcPoint end[5];
            cross(bolt.segments[i], bolt.width[i], bolt.reach[i], end);
            p[9] = project(end[4]);
            const int x4 = screen_x(p[4]), y4 = screen_y(p[4]), x9 = screen_x(p[9]), y9 = screen_y(p[9]);
            // The bolt stops at a segment that starts off the PS1's screen and leads away
            if ((y4 < y9 ? y4 > kFrameHeight : y4 < 0) || (x4 < x9 ? x4 > kFrameWidth : x4 < 0)) {
                reached_end = false;
                break;
            }
            for (int n = 0; n < 4; ++n) {
                p[5 + n] = project(end[n]);
            }
            const int segment_depth = chip.average_place();
            const int depth = (previous_depth + segment_depth) >> 1;
            if (depth >= 1) {
                // The drawing mode comes last, since the shapes at a place draw last made first
                const ArcCorner* pieces[4][4] = {{&p[4], &p[9], &p[2], &p[7]},
                                                 {&p[1], &p[6], &p[4], &p[9]},
                                                 {&p[4], &p[9], &p[3], &p[8]},
                                                 {&p[0], &p[5], &p[4], &p[9]}};
                const uint32_t middle_first[4] = {faded(color_a, fade), faded(color_b, fade), 0, 0};
                const uint32_t middle_last[4] = {0, 0, faded(color_a, fade), faded(color_b, fade)};
                const uint32_t number = 1 + uint32_t((j * 6 + i) * 5);
                for (int piece = 0; piece < 4; ++piece) {
                    add_polygon(depth, number + uint32_t(piece),
                                (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24, 4, pieces[piece],
                                (piece & 1) ? middle_last : middle_first);
                }
                add_mode(depth, number + 4);
            }
            for (int n = 0; n < 5; ++n) {
                p[n] = p[5 + n];
            }
            tip = end[4];
            previous_depth = segment_depth;
            color_a = color_b;
            color_b -= 0x080808;
        }
        if (!reached_end) {
            continue;
        }
        // The glow around the bolt's end, turned with its last segment
        auto ring_point = [&](int step) {
            const ArcPoint t =
                turn(bolt.segments[5], g_cosTable64[step & 0x3F] >> 6, -(g_sinTable64[step & 0x3F] >> 6), 0);
            ArcPoint out{};
            for (int i = 0; i < 3; ++i) {
                out.whole[i] = int16_t(t.whole[i] + tip.whole[i]);
                out.world[i] = tip.world[i] + t.world[i];
            }
            return out;
        };
        project(ring_point(0));
        project(tip);
        for (int i = 0; i < 8; ++i) {
            project(ring_point(i * 8 + 8));
            const ArcCorner corners[3] = {last_corners[0], last_corners[1], last_corners[2]};
            project(tip);
            const int depth = chip.average_place();
            if (depth >= 1) {
                const ArcCorner* triangle[3] = {&corners[0], &corners[1], &corners[2]};
                const uint32_t colors[3] = {0, faded(glow, fade), 0};
                const uint32_t number = 91 + uint32_t(j * 8 + i) * 2;
                add_polygon(depth, number, (kPolygon | kShaded | kSeeThrough) << 24, 3, triangle, colors);
                add_mode(depth, number + 1);
            }
        }
    }
    if (!draw.has_ball || !drawn) {
        return;
    }
    // The ball is a disc facing the camera, placed halfway between each piece's average and a point 280 nearer
    const ArcPoint nearer = from_place(turn(draw.ball_turn, 0, 0, -280));
    project(nearer);
    const int ball_depth = chip.depths[3] >> 2;
    const ArcPoint middle = from_place(ArcPoint{});
    auto rim = [&](int step) {
        return from_place(turn(draw.ball_turn, g_cosTable64[step & 0x3F] * ball_radius >> 12,
                               -(g_sinTable64[step & 0x3F] * ball_radius >> 12), 0));
    };
    // 1/16 of the way in from the rim, on the screen
    auto inward = [&](const ArcCorner& edge, const ArcCorner& center) {
        ArcCorner c;
        if (exact) {
            const int x = (int(int16_t(edge.screen)) * 15 + int16_t(center.screen)) >> 4;
            const int y = (int(int16_t(edge.screen >> 16)) * 15 + int16_t(center.screen >> 16)) >> 4;
            c.screen = uint32_t(uint16_t(x)) | uint32_t(y) << 16;
        } else {
            c.x = (edge.x * 15 + center.x) / 16;
            c.y = (edge.y * 15 + center.y) / 16;
            c.distance = (edge.distance * 15 + center.distance) / 16;
        }
        return c;
    };
    project(rim(0));
    project(middle);
    for (int j = 0; j < 16; ++j) {
        project(rim(j * 4 + 4));
        const ArcCorner p0 = last_corners[0], p1 = last_corners[1], p2 = last_corners[2];
        const ArcCorner p3 = project(middle);
        const int depth = (chip.average_place() + ball_depth) >> 1;
        if (depth < 1) {
            continue;
        }
        const ArcCorner p4 = inward(p0, p1), p5 = inward(p2, p3);
        const uint32_t number = 139 + uint32_t(j) * 3;
        const ArcCorner* inside[3] = {&p4, &p1, &p5};
        const uint32_t inside_colors[3] = {ball_color, 0, ball_color};
        add_polygon(depth, number, (kPolygon | kShaded | kSeeThrough) << 24, 3, inside, inside_colors);
        const ArcCorner* band[4] = {&p0, &p4, &p2, &p5};
        const uint32_t band_colors[4] = {0, ball_color, 0, ball_color};
        add_polygon(depth, number + 1, (kPolygon | kFourCorners | kShaded | kSeeThrough) << 24, 4, band,
                    band_colors);
        add_mode(depth, number + 2);
    }
}

}  // namespace

// The bolts are drawn anew at random each frame, so the frame before's fade out as the frame drawn's fade in
void make_charge_arcs_item(const GameFrame& frame, const ChargeArcsDraw& draw, bool exact, bool moving, int item,
                           std::vector<Shape>& shapes)
{
    View view = gte_view(draw.camera.turn, draw.camera.place, exact);
    float place[3] = {float(draw.place[0]), float(draw.place[1]), float(draw.place[2])};
    uint32_t glow = draw.glow, ball_color = draw.ball_color;
    int ball_radius = draw.ball_radius;
    float fade_in = 1;
    if (!exact && moving) {
        view = frame_view(frame, draw.camera, draw.first, view);
        if (draw.before >= 0) {
            const ChargeArcsDraw& earlier = g_game_frames[g_before].charge_arcs[size_t(draw.before)];
            for (int i = 0; i < 3; ++i) {
                place[i] = float(earlier.place[i]) + float(draw.place[i] - earlier.place[i]) * g_progress;
            }
            glow = color_between(earlier.glow, draw.glow);
            if (earlier.has_ball && draw.has_ball) {
                ball_radius = go_between(earlier.ball_radius, draw.ball_radius);
                ball_color = color_between(earlier.ball_color, draw.ball_color);
            }
            fade_in = g_progress;
            if (fade_in < 1) {
                make_charge_arcs(draw, view, exact, place, earlier, 1 - fade_in, false, glow, ball_radius,
                                 ball_color, item, shapes);
            }
        }
    }
    make_charge_arcs(draw, view, exact, place, draw, fade_in, true, glow, ball_radius, ball_color, item, shapes);
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIRayBurst(const void* unit, unsigned brightness)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    RayBurstDraw& draw = begin_draw(frame.ray_bursts, unit);
    std::memcpy(draw.place, &static_cast<const Unit*>(unit)->position, 3 * sizeof(int16_t));
    draw.brightness = brightness;
    draw.first_ray = frame.burst_rays.size();
}

void AddFIRayBurstRay(unsigned start, unsigned end, unsigned color, int height)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    if (RayBurstDraw* burst = drawing(frame.ray_bursts)) {
        frame.burst_rays.push_back(BurstRay{uint16_t(start), uint16_t(end), color, int16_t(height)});
        ++burst->rays;
    }
}

void EndFIRayBurst()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].ray_bursts, ItemKind::kRayBurst);
}

void BeginFIBlastRing(const void* unit, int radius, int height, unsigned color, int downward)
{
    using namespace frame_interpolation;
    BlastRingDraw& draw = begin_draw(g_game_frames[g_building].blast_rings, unit);
    std::memcpy(draw.place, &static_cast<const Unit*>(unit)->position, 3 * sizeof(int16_t));
    draw.radius = radius;
    draw.height = height;
    draw.color = color;
    draw.downward = downward != 0;
}

void AddFIBlastRingSegment(unsigned step)
{
    using namespace frame_interpolation;
    BlastRingDraw* ring = drawing(g_game_frames[g_building].blast_rings);
    if (ring && ring->bands < 16) {
        ring->steps[ring->bands++] = uint8_t(step);
    }
}

void EndFIBlastRing()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].blast_rings, ItemKind::kBlastRing);
}

void BeginFITeleportLight(const void* unit, int pitch, int length, const uint32_t* colors)
{
    using namespace frame_interpolation;
    TeleportLightDraw& draw = begin_draw(g_game_frames[g_building].teleport_lights, unit);
    std::memcpy(draw.place, &static_cast<const Unit*>(unit)->position, 3 * sizeof(int16_t));
    draw.pitch = int16_t(pitch);
    draw.length = length;
    std::copy_n(colors, 8, draw.colors);
    draw.frame_counter = g_frameCounter;
    draw.farthest = g_drawDistance;
}

void EndFITeleportLight()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].teleport_lights, ItemKind::kTeleportLight);
}

void BeginFISeraLaserBeam(const void* beam, const void* turn, int size, int segments)
{
    using namespace frame_interpolation;
    SeraLaserBeamDraw& draw = begin_draw(g_game_frames[g_building].sera_laser_beams, beam);
    const auto& place = static_cast<const Model*>(beam)->position;
    draw.place[0] = place.components.x.parts.units;
    draw.place[1] = place.components.y.parts.units;
    draw.place[2] = place.components.z.parts.units;
    std::memcpy(draw.turn, turn, 3 * sizeof(int16_t));
    draw.size = size;
    draw.segments = segments;
    draw.frame_counter = g_frameCounter;
}

void EndFISeraLaserBeam()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].sera_laser_beams, ItemKind::kSeraLaserBeam);
}

void BeginFIGroundShockwave(const void* model, int x, int y, int z, int radius, int band_height, int time_left,
                            const void* texture)
{
    using namespace frame_interpolation;
    GroundShockwaveDraw& draw = begin_draw(g_game_frames[g_building].ground_shockwaves, model);
    draw.place[0] = int16_t(x);
    draw.place[1] = int16_t(y);
    draw.place[2] = int16_t(z);
    draw.radius = radius;
    draw.band_height = band_height;
    draw.time_left = time_left;
    uint16_t values[4];
    std::memcpy(values, texture, sizeof(values));
    draw.texture_page = values[0];
    draw.palette = values[1];
    draw.brightness = values[2];
    draw.scroll_speed = values[3];
    draw.frame_counter = g_frameCounter;
    draw.farthest = g_pointDrawDistance;
}

void EndFIGroundShockwave()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].ground_shockwaves, ItemKind::kGroundShockwave);
}

void BeginFIBlackHole(const void* hole, int start, int height, int outward, unsigned frame_page)
{
    using namespace frame_interpolation;
    BlackHoleDraw& draw = begin_draw(g_game_frames[g_building].black_holes, hole);
    std::memcpy(draw.place, &static_cast<const Unit*>(hole)->position, 3 * sizeof(int16_t));
    draw.start = start;
    draw.height = height;
    draw.outward = outward != 0;
    draw.frame_page = frame_page;
    draw.wide = g_screenExtraWidth > 0;
    draw.farthest = g_drawDistance * 4;
}

void BeginFITongue(const void* segment, int x, int y, int z, const void* turn, int radius, int length, int first,
                   int last, const void* parent, const void* colors, const void* joined)
{
    using namespace frame_interpolation;
    TongueDraw& draw = begin_draw(g_game_frames[g_building].tongues, segment);
    draw.place[0] = int16_t(x);
    draw.place[1] = int16_t(y);
    draw.place[2] = int16_t(z);
    std::memcpy(draw.turn, turn, 3 * sizeof(int16_t));
    draw.radius = radius;
    draw.length = length;
    draw.first_segment = first != 0;
    draw.last_segment = last != 0;
    draw.parent = parent;
    std::memcpy(draw.colors, colors, sizeof(draw.colors));
    draw.farthest = g_drawDistance;
    draw.joined_from = joined;
}

void EndFITongue(void)
{
    using namespace frame_interpolation;
    if (TongueDraw* draw = drawing(g_game_frames[g_building].tongues)) {
        std::memcpy(draw->joined, draw->joined_from, sizeof(draw->joined));
    }
    end_draw(g_game_frames[g_building].tongues, ItemKind::kTongue);
}

void BeginFIRibbonTrail(const void* trail, const short* x, const short* y, const short* z, int head, int count,
                        int newest_depth, int older_depth, int size_step)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    RibbonTrailDraw& draw = begin_draw(frame.ribbon_trails, trail);
    draw.farthest = g_pointDrawDistance;
    draw.size_step = size_step;
    draw.first_depth = int16_t(newest_depth);
    draw.first_older_depth = int16_t(older_depth);
    draw.first_point = frame.ribbon_points.size();
    for (int j = 0; j < count; ++j) {
        const int ring_index = ((head - j) % 26 + 26) % 26;
        frame.ribbon_points.push_back({int16_t(x[ring_index]), int16_t(y[ring_index]), int16_t(z[ring_index])});
    }
    draw.points = size_t(std::max(count, 0));
}

void EndFIRibbonTrail()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].ribbon_trails, ItemKind::kRibbonTrail);
}

void BeginFIChargeArcs(const void* unit, int bolt_length, unsigned phase, unsigned glow)
{
    using namespace frame_interpolation;
    ChargeArcsDraw& draw = begin_draw(g_game_frames[g_building].charge_arcs, unit);
    std::memcpy(draw.place, &static_cast<const Unit*>(unit)->position, 3 * sizeof(int16_t));
    draw.bolt_length = bolt_length;
    draw.phase = uint8_t(phase);
    draw.glow = glow & 0xFFFFFF;
    draw.bolts = 0;
}

void FIChargeArcsBall(int radius, const void* turn, unsigned color)
{
    using namespace frame_interpolation;
    ChargeArcsDraw* draw = drawing(g_game_frames[g_building].charge_arcs);
    if (draw) {
        draw->has_ball = true;
        std::memcpy(draw->ball_turn, turn, sizeof(draw->ball_turn));
        draw->ball_radius = radius;
        draw->ball_color = color & 0xFFFFFF;
    }
}

void AddFIChargeArcBolt(unsigned seed)
{
    using namespace frame_interpolation;
    ChargeArcsDraw* draw = drawing(g_game_frames[g_building].charge_arcs);
    if (draw && draw->bolts < 3) {
        draw->seeds[draw->bolts++] = seed;
    }
}

void EndFIChargeArcs()
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].charge_arcs, ItemKind::kChargeArcs);
}

void EndFIBlackHole(const void* end)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    frame.points_skipped = false;
    if (BlackHoleDraw* draw = drawing(frame.black_holes)) {
        draw->end = static_cast<const uint8_t*>(end);
        add_item(frame, ItemKind::kBlackHole, frame.black_holes.size() - 1, nullptr, draw->first, draw->end, -1, true);
    }
}

}  // extern "C"
