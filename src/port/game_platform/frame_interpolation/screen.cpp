#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

// The spinning wipe (DrawSpinningScreenWipe, RotateScreenQuadCorners), its time going on in fractions between frames.
// A frame between game frames adds or takes away only its share of the tiles' light (every fourth game frame).
void make_spinning_wipe_item(const SpinningWipeDraw& draw, bool exact, bool moving, int item,
                             std::vector<Shape>& shapes)
{
    const double elapsed = draw.elapsed - (!exact && moving ? double(1 - g_progress) : 0.0);
    const bool smooth = elapsed != draw.elapsed;
    const int columns = ((draw.screen_mode >> 1) + 1) * 10;
    const double middle_x = ((draw.screen_mode >> 1) + 1) * 160, middle_y = (((draw.screen_mode + 1) >> 1) + 1) * 120;
    const double angle = elapsed * 128 * portable_math::kGameAngleStep, scale = (elapsed + 64) * 64;
    const double cosine = portable_math::cos(angle) * 4096, sine = portable_math::sin(angle) * 4096;
    const auto* end = reinterpret_cast<const uint32_t*>(draw.end);
    int tile = -1;
    for (const auto* packet = reinterpret_cast<const uint32_t*>(draw.first); packet < end;
         packet += packet_length(packet) + 1, ++tile) {
        const uint32_t length = packet_length(packet);
        if (tile < 0 || !smooth || length != 9) {
            Shape& shape = new_shape(shapes, -1, item, length);
            std::copy_n(packet + 1, length, shape.packet + 1);
            continue;
        }
        const int row = tile / columns, column = tile % columns;
        Shape& shape = new_shape(shapes, -1, item, 9);
        uint32_t* p = shape.packet;
        std::copy_n(packet + 1, 9, p + 1);
        const uint32_t blend = (packet[5] >> 21) & 3;  // its texture page's semi-transparency, 0 for half and half
        if (blend != 0) {
            p[1] = (p[1] & 0xFF000000) | color_between(0, p[1]);
        }
        shape.floats = true;
        for (int j = 0; j < 2; ++j) {
            for (int k = 0; k < 2; ++k) {
                const int corner = j * 2 + k;
                const double from_x = k * 32 - middle_x + column * 32, from_y = row * 20 + j * 20 - middle_y;
                const double x = (from_x * cosine - from_y * sine) / 256 * scale / 65536 + middle_x;
                const double y = (from_x * sine + from_y * cosine) / 256 * scale / 65536 + middle_y;
                shape.x[corner] = float(x);
                shape.y[corner] = float(y);
            }
        }
    }
}

// A ring of the Parabola Gun's ripple (RippleWeaponEffect_DrawShockwaveRipple), 32 pieces around its point that each
// draw the frame under them again from a little nearer the middle. Between frames it grows from the frame before's.
void make_ripple_item(const RippleDraw& draw, bool exact, bool moving, int item, std::vector<Shape>& shapes)
{
    const RippleDraw* const earlier =
        !exact && moving && draw.before >= 0 ? &g_game_frames[g_before].ripples[size_t(draw.before)] : nullptr;
    double inner = draw.inner, outer = draw.outer;
    if (earlier) {
        inner = earlier->inner + (draw.inner - earlier->inner) * double(g_progress);
        outer = earlier->outer + (draw.outer - earlier->outer) * double(g_progress);
    }
    const bool smooth = inner != draw.inner || outer != draw.outer;
    // A corner at an angle in 4096ths of a turn, on the game's whole pixels unless it goes between frames
    auto spot = [&](int angle, double radius, double* out) {
        const int16_t* const sine_cosine = &rcossin_tbl[2 * (angle & 0xFFF)];
        if (smooth) {
            out[0] = draw.center[0] + sine_cosine[1] * radius / 4096;
            out[1] = draw.center[1] + sine_cosine[0] * radius / 4096;
        } else {
            out[0] = int16_t(draw.center[0] + (sine_cosine[1] * int(radius) >> 12));
            out[1] = int16_t(draw.center[1] + (sine_cosine[0] * int(radius) >> 12));
        }
    };
    const double left = -draw.extra_width, right = kFrameWidth + draw.extra_width;
    const uint32_t frame_page = 0x100 | (uint32_t(draw.frame_y & 0x100) >> 4) | (uint32_t(draw.frame_y & 0x200) << 2);
    const auto* const game = reinterpret_cast<const uint32_t*>(draw.first);
    constexpr int kPacketWords = 10;  // a POLY_FT4
    const int game_pieces = int(reinterpret_cast<const uint32_t*>(draw.end) - game) / kPacketWords;
    // Each piece is linked in front of the one before, so the last is drawn first
    for (int piece = 32; piece >= 1; --piece) {
        const int angle = piece * 128;
        // The outer and inner corners at the piece's earlier angle, then at its later one
        double corners[4][2];
        spot(angle - 128, outer, corners[0]);
        spot(angle - 128, inner, corners[1]);
        spot(angle, outer, corners[2]);
        spot(angle, inner, corners[3]);
        for (int c = draw.all_corners_held ? 3 : 2; c >= 0; --c) {
            corners[c][0] = std::clamp(corners[c][0], left, right);
            corners[c][1] = std::clamp(corners[c][1], 0.0, double(kFrameHeight));
        }
        // With its inner corner at the later angle from x 128 on, it reads the texture page 64 pixels on
        const int quarter = (angle & 0xF00) >> 10;
        const bool right_page = corners[3][0] >= 128;
        const int shift = (quarter == 0 || quarter == 3 ? -draw.shift : draw.shift) - (right_page ? 64 : 0);
        // The game's own packet, for the halves of its words the game leaves as they were
        const uint32_t* const kept = piece <= game_pieces ? game + kPacketWords * (piece - 1) : nullptr;
        Shape& shape = new_shape(shapes, -1, item, 9);
        uint32_t* p = shape.packet;
        p[1] = 0x2C808080;
        const int order[4] = {3, 1, 2, 0};
        for (int i = 0; i < 4; ++i) {
            const double* const corner = corners[order[i]];
            double u = corner[0] + shift, v = corner[1];
            // At 4:3 a place past the page wraps in its byte, as in the game's packet. On a wide screen the frame
            // copy reads it where it lies.
            if (smooth && draw.extra_width == 0) {
                u -= 256 * std::floor(u / 256);
                v -= 256 * std::floor(v / 256);
            }
            const uint32_t high = i == 1 ? (frame_page | (right_page ? 1 : 0)) << 16
                                  : kept  ? kept[3 + 2 * i] & 0xFFFF0000
                                          : 0;
            p[3 + 2 * i] =
                high | uint32_t(uint8_t(int32_t(std::floor(v)))) << 8 | uint8_t(int32_t(std::floor(u)));
            if (smooth) {
                shape.x[i] = float(corner[0]);
                shape.y[i] = float(corner[1]);
                shape.texture[i] = {float(u), float(v)};
            } else {
                p[2 + 2 * i] = uint32_t(uint16_t(int16_t(corner[1]))) << 16 | uint16_t(int16_t(corner[0]));
            }
        }
        shape.floats = shape.exact_texture = smooth;
    }
}

// The sub-screen's background (DrawScrollingBackground), its frame counter going on between the two frames' so the
// pattern slides by fractions of a pixel.
void make_scrolling_background_item(const ScrollingBackgroundDraw& draw, bool exact, bool moving, int item,
                                    std::vector<Shape>& shapes)
{
    const int halved = draw.ticks == 1 ? 1 : 0;
    double steps = double((draw.counter >> halved) & 0x3F);
    const bool smooth = !exact && moving;
    if (smooth) {
        // Halved, the game's step changes every other frame; the smooth one stays within a quarter of it
        const double counter = draw.counter + double(g_progress) - 1 - 0.5 * halved;
        steps = std::fmod(counter / double(1 << halved) + 64.0, 64.0);
    }
    const double within = std::fmod(steps, 16.0);
    const int sixteens = int(steps / 16) & 3;
    new_shape(shapes, -1, item, 1).packet[1] = game_display::kDrawingMode | INTERFACE_TEXTURE_PAGE;
    const int extra = (draw.extra_width + 15) >> 4;
    for (int j = 0; j < 16; ++j) {
        for (int i = -extra; i < 21 + extra; ++i) {
            const uint32_t u = uint8_t((((sixteens * 15 + i) * 16) & 0x3F) + 48);
            const uint32_t v = uint8_t((((sixteens * 15 + j) * 16) & 0x3F) + 32);
            const double x = i * 16 + within - 16, y = j * 16 + within - 16;
            Shape& shape = new_shape(shapes, -1, item, 3);
            uint32_t* p = shape.packet;
            p[1] = 0x7C808080;
            p[2] = uint32_t(uint16_t(int(std::floor(y)))) << 16 | uint16_t(int(std::floor(x)));
            p[3] = u | (v | 0x7F9200) << 8;
            if (smooth) {
                shape.floats = true;
                shape.x[0] = float(x);
                shape.y[0] = float(y);
            }
        }
    }
}

}  // namespace frame_interpolation

extern "C" {

void BeginFIScrollingBackground(unsigned counter, unsigned ticks)
{
    using namespace frame_interpolation;
    static const int kBackground = 0;
    ScrollingBackgroundDraw& draw = begin_draw(g_game_frames[g_building].scrolling_backgrounds, &kBackground);
    draw.counter = uint8_t(counter);
    draw.ticks = int(ticks);
    draw.extra_width = g_screenExtraWidth;
}

void EndFIScrollingBackground(void)
{
    using namespace frame_interpolation;
    GameFrame& frame = g_game_frames[g_building];
    frame.points_skipped = false;
    if (ScrollingBackgroundDraw* draw = drawing(frame.scrolling_backgrounds)) {
        draw->end = next_packet();
        add_item(frame, ItemKind::kScrollingBackground, frame.scrolling_backgrounds.size() - 1, nullptr, draw->first,
                 draw->end, -1, true);
    }
}

void BeginFISpinningWipe(const void* wipe, int elapsed, int screen_mode)
{
    using namespace frame_interpolation;
    SpinningWipeDraw& draw = begin_draw(g_game_frames[g_building].spinning_wipes, wipe);
    draw.elapsed = elapsed;
    draw.screen_mode = screen_mode;
}

void EndFISpinningWipe(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].spinning_wipes, ItemKind::kSpinningWipe);
}

void BeginFIRipple(const void* ring, int inner_radius, int outer_radius)
{
    using namespace frame_interpolation;
    const Unit* const unit = static_cast<const Unit*>(ring);
    RippleDraw& draw = begin_draw(g_game_frames[g_building].ripples, ring);
    draw.center[0] = unit->position.x;
    draw.center[1] = unit->position.y;
    draw.inner = inner_radius;
    draw.outer = outer_radius;
    draw.shift = int8_t(unit->spawn.settings.spawnSetting3);
    draw.frame_y = g_currentDrawBuffer->draw.clip.y;
    draw.all_corners_held = FixingOriginalBugs() != 0;
    draw.extra_width = g_screenExtraWidth;
}

void EndFIRipple(void)
{
    using namespace frame_interpolation;
    end_draw(g_game_frames[g_building].ripples, ItemKind::kRipple);
}

}  // extern "C"
