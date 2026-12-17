// The screen's fade (UpdateScreenFadeOverlay), tint (DrawScreenTint) and the wipes over it (styles 1 to 5 and
// the area the others reveal through)
#include "game_platform/screens/ui_screens.h"

#include "game_platform/drawing/game_display.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>

extern "C" {
#include "gpu_primitives.h"

extern int16_t g_sinTable64[64];
extern int16_t g_cosTable64[64];
}

namespace {

namespace ui = game_display::ui;

constexpr int kFadePart = 1;
constexpr int kTintPart = 2;
constexpr int kRingPart = 3;
constexpr int kBandsPart = 4;
constexpr int kAreaPart = 5;
constexpr int kCirclePart = 6;
constexpr int kDimPart = 7;

float progress()
{
    return ui::frames_between() ? ui::progress() : 1.0f;
}

uint32_t color_between(uint32_t before, uint32_t now, float t)
{
    uint32_t color = 0;
    for (int shift = 0; shift < 24; shift += 8) {
        const float channel = ui_screens::between(float((before >> shift) & 0xFF), float((now >> shift) & 0xFF), t);
        color |= uint32_t(std::lround(channel)) << shift;
    }
    return color;
}

// A see-through four-cornered shape, its corners in the PS1's order, split as the PS1 splits it
void see_through_quad(const float (&x)[4], const float (&y)[4], const uint32_t (&colors)[4])
{
    ui::shaded_triangle({x[0], y[0], x[1], y[1], x[2], y[2]}, {colors[0], colors[1], colors[2]}, true);
    ui::shaded_triangle({x[1], y[1], x[2], y[2], x[3], y[3]}, {colors[1], colors[2], colors[3]}, true);
}

struct Fade {
    int16_t level = 0;
    uint16_t page = 0;  // its semi-transparency, adding or taking away
    int16_t width = 0, height = 0;
};
ui_screens::FrameStates<Fade> g_fade;

void draw_fade(const uint32_t* words, size_t count)
{
    if (!g_fade.take_words(words, count)) {
        return;
    }
    const Fade& now = g_fade.now();
    const Fade& then = g_fade.before();
    const float level = then.page == now.page ? ui_screens::between(then.level, now.level, progress()) : now.level;
    const uint32_t gray = uint32_t(std::lround(level)) * 0x010101;
    ui::drawing_mode(game_display::kDrawingMode | now.page);
    ui::shaded_rectangle(0, 0, now.width, now.height, {gray, gray, gray, gray}, true);
}

struct Tint {
    uint32_t color = 0;
    int16_t width = 0, height = 0;
};
ui_screens::FrameStates<Tint> g_tint;

void draw_tint(const uint32_t* words, size_t count)
{
    if (!g_tint.take_words(words, count)) {
        return;
    }
    const Tint& now = g_tint.now();
    const uint32_t color = color_between(g_tint.before().color, now.color, progress());
    ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::kAddBlend);
    ui::shaded_rectangle(0, 0, now.width, now.height, {color, color, color, color}, true);
}

// The tile over the whole screen that takes the same amount off the frame each game frame, or adds it (style 1).
// The chip stops each color at 0 and 255, so a share of it gives the PS1's frame that share of a game frame later.
struct Dim {
    uint32_t mode = 0;  // the drawing-mode command, with its semi-transparency
    uint32_t color = 0;
    int16_t width = 0, height = 0;
};
ui_screens::FrameStates<Dim> g_dim;

void draw_dim(const uint32_t* words, size_t count)
{
    if (!g_dim.take_words(words, count)) {
        return;
    }
    const Dim& now = g_dim.now();
    // The wipes darken or lighten what the game frame before left, since game frames aren't cleared, so a frame partway
    // through a game frame adds only its share
    const uint32_t color = ui_screens::scaled(now.color, progress());
    ui::drawing_mode(now.mode);
    ui::shaded_rectangle(0, 0, now.width, now.height, {color, color, color, color}, true);
}

// A ring of 32 pieces around a point, from the inner radius to the outer one, as the round wipes draw it
// (styles 3 and 4)
struct Ring {
    int16_t inner = 0, outer = 0;
    int16_t x = 0, y = 0;
    int16_t shift = 0;  // shifts the sine down, 11 instead of 12 when the frame is twice as tall
    uint16_t page = 0;
    uint32_t inner_color = 0, outer_color = 0;
};
ui_screens::FrameStates<Ring> g_ring;

void ring_corner(const Ring& ring, int step, int radius, float& x, float& y)
{
    x = float((g_cosTable64[step & 63] * radius >> 12) + ring.x);
    y = float((g_sinTable64[step & 63] * radius >> ring.shift) + ring.y);
}

void draw_ring(const uint32_t* words, size_t count)
{
    if (!g_ring.take_words(words, count)) {
        return;
    }
    const Ring& now = g_ring.now();
    const Ring& then = g_ring.before();
    const bool same = then.x == now.x && then.y == now.y && then.shift == now.shift &&
                      then.inner_color == now.inner_color && then.outer_color == now.outer_color;
    const float t = same ? progress() : 1.0f;
    const uint32_t inner = ui_screens::scaled(now.inner_color, progress());
    const uint32_t outer = ui_screens::scaled(now.outer_color, progress());
    ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDrawOnDisplay | ps1_gpu::kDither | now.page);
    for (int step = 0; step < 64; step += 2) {
        float x[4], y[4];
        const int radii[4] = {0, 0, 1, 1};
        for (int k = 0; k < 4; ++k) {
            const int at = step + (k & 1) * 2;
            float x0, y0, x1, y1;
            ring_corner(then, at, radii[k] ? then.outer : then.inner, x0, y0);
            ring_corner(now, at, radii[k] ? now.outer : now.inner, x1, y1);
            x[k] = ui_screens::between(x0, x1, t);
            y[k] = ui_screens::between(y0, y1, t);
        }
        see_through_quad(x, y, {inner, inner, outer, outer});
    }
}

// The game's closing circle (style 4, closing circle).
struct Circle {
    int16_t count = 0, start = 0;  // the ring's count in 16ths, from start down to 0, where it has closed
    int16_t x = 0, y = 0, shift = 0;
    uint16_t page = 0;
};
ui_screens::FrameStates<Circle> g_circle;

// The game's ring at a count, from r0, where it takes off nothing, to r1, where it takes off everything
void ring_at(int count, int& r0, int& r1)
{
    if (count > 5) {
        r0 = count * 3 - 16;
        r1 = r0 + 80;
    } else {
        r0 = 0;
        r1 = count * 6;
    }
}

// How much of the screen's color the rings from start down to a whole count take off at a radius, 0 to 1
float taken_off_at(int start, int count, float radius)
{
    if (count <= 0) {
        return 1;
    }
    float sum = 0;
    for (int ring = start; ring >= count && sum < 1; --ring) {
        int r0 = 0, r1 = 0;
        ring_at(ring, r0, r1);
        sum += std::clamp((radius - float(r0)) / float(r1 - r0), 0.0f, 1.0f);
    }
    return std::min(sum, 1.0f);
}

// The same partway between two counts
float taken_off(const Circle& circle, float radius)
{
    if (circle.start == 0) {
        return 0;
    }
    const int whole = circle.count / 16, part = circle.count % 16;
    const float at_whole = taken_off_at(circle.start, whole, radius);
    if (part == 0) {
        return at_whole;
    }
    return ui_screens::between(taken_off_at(circle.start, whole + 1, radius), at_whole, float(16 - part) / 16);
}

void draw_circle(const uint32_t* words, size_t count)
{
    if (!g_circle.take_words(words, count)) {
        return;
    }
    const Circle& now = g_circle.now();
    const Circle& then = g_circle.before().start == now.start ? g_circle.before() : now;
    const float t = progress();
    const auto amount = [&](float radius) {
        return ui_screens::between(taken_off(then, radius), taken_off(now, radius), t);
    };
    const auto corner = [&](int step, float radius, float& x, float& y) {
        x = float(g_cosTable64[step & 63]) * radius / 4096 + float(now.x);
        y = float(g_sinTable64[step & 63]) * radius / float(1 << now.shift) + float(now.y);
    };
    // Rings 3 units wide from the current ring's inner radius until all is taken off, then one to past the corners
    int r0 = 0, r1 = 0;
    ring_at(std::max(now.count / 16, 1), r0, r1);
    const float reach = std::sqrt(float(now.x) * float(now.x) + float(now.y) * float(now.y)) + 8;
    float inner = now.count / 16 > 5 ? float(r0) : 0;
    float inner_amount = amount(inner);
    ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDrawOnDisplay | ps1_gpu::kDither | now.page);
    while (inner < reach) {
        const float outer = inner_amount >= 1 ? reach : std::min(inner + 3, reach);
        const float outer_amount = inner_amount >= 1 ? 1 : amount(outer);
        if (outer_amount > 0) {
            const uint32_t taken_inner = uint32_t(std::lround(inner_amount * 255)) * 0x010101;
            const uint32_t taken_outer = uint32_t(std::lround(outer_amount * 255)) * 0x010101;
            for (int step = 0; step < 64; step += 2) {
                float x[4], y[4];
                corner(step, inner, x[0], y[0]);
                corner(step + 2, inner, x[1], y[1]);
                corner(step, outer, x[2], y[2]);
                corner(step + 2, outer, x[3], y[3]);
                see_through_quad(x, y, {taken_inner, taken_inner, taken_outer, taken_outer});
            }
        }
        inner = outer;
        inner_amount = outer_amount;
    }
}

// The two bands that close in from the top and the bottom (style 5)
struct Bands {
    int16_t band = 0;
    int16_t width = 0, height = 0;
    uint16_t page = 0;
};
ui_screens::FrameStates<Bands> g_bands;

void draw_bands(const uint32_t* words, size_t count)
{
    if (!g_bands.take_words(words, count)) {
        return;
    }
    const Bands& now = g_bands.now();
    const float band = ui_screens::between(g_bands.before().band, now.band, progress());
    const float w = now.width, h = now.height;
    ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDrawOnDisplay | ps1_gpu::kDither | now.page);
    const uint32_t edge = ui_screens::scaled(0x404040, progress());
    const uint32_t colors[4] = {0, 0, edge, edge};
    see_through_quad({0, w, 0, w}, {band, band, band - 64, band - 64}, colors);
    see_through_quad({0, w, 0, w}, {h - band, h - band, h - band + 64, h - band + 64}, colors);
}

// The drawing area the horizontal, vertical and box wipes show the new frame through, growing each game frame
struct Area {
    int16_t x = 0, y = 0, width = 0, height = 0;
};
ui_screens::FrameStates<Area> g_area;

void draw_area(const uint32_t* words, size_t count)
{
    if (!g_area.take_words(words, count)) {
        return;
    }
    const Area& now = g_area.now();
    const Area& then = g_area.before();
    const float t = progress();
    ui::area(ui_screens::between(then.x, now.x, t), ui_screens::between(then.y, now.y, t),
             ui_screens::between(then.width, now.width, t), ui_screens::between(then.height, now.height, t));
}

}  // namespace

namespace screen_effects_ui {

void draw(int part, const uint32_t* state, size_t words)
{
    switch (part) {
    case kFadePart:
        draw_fade(state, words);
        break;
    case kTintPart:
        draw_tint(state, words);
        break;
    case kRingPart:
        draw_ring(state, words);
        break;
    case kBandsPart:
        draw_bands(state, words);
        break;
    case kAreaPart:
        draw_area(state, words);
        break;
    case kCirclePart:
        draw_circle(state, words);
        break;
    case kDimPart:
        draw_dim(state, words);
        break;
    }
}

std::string describe(int part, const uint32_t*, size_t)
{
    static const char* const kinds[] = {"", "the screen's fade", "the screen's tint", "a round wipe",
                                        "the wipe's closing bands", "the area a wipe shows the new frame through",
                                        "the closing circle", "the wipe that dims or brightens the whole frame"};
    char text[96];
    std::snprintf(text, sizeof(text), "%s, drawn at every frame",
                  part >= 1 && part < int(std::size(kinds)) ? kinds[part] : "a wipe");
    return text;
}

}  // namespace screen_effects_ui

extern "C" {

int DrawScreenFadeUI(int level, uint32_t page, int width, int height)
{
    const Fade state{int16_t(level), uint16_t(page), int16_t(width), int16_t(height)};
    ui_screens::link_mark(1, ui_screens::kScreenEffects, kFadePart, &state, sizeof(state));
    return 1;
}

int DrawScreenTintUI(uint32_t color, int width, int height)
{
    const Tint state{color & 0xFFFFFF, int16_t(width), int16_t(height)};
    ui_screens::link_mark(3, ui_screens::kScreenEffects, kTintPart, &state, sizeof(state));
    return 1;
}

int DrawWipeRingUI(int inner, int outer, int x, int y, int shift, uint32_t page, uint32_t inner_color,
                   uint32_t outer_color)
{
    const Ring state{int16_t(inner), int16_t(outer), int16_t(x),   int16_t(y), int16_t(shift), uint16_t(page),
                     inner_color,    outer_color};
    ui_screens::link_mark(2, ui_screens::kScreenEffects, kRingPart, &state, sizeof(state));
    return 1;
}

int DrawWipeDimUI(const void* packets)
{
    struct DimPackets {
        DR_MODE mode;
        TILE tile;
    } game;
    std::memcpy(&game, packets, sizeof(game));
    const TILE& tile = game.tile;
    const Dim state{game.mode.code[0], uint32_t(tile.r0) | uint32_t(tile.g0) << 8 | uint32_t(tile.b0) << 16, tile.w,
                    tile.h};
    ui_screens::link_mark(2, ui_screens::kScreenEffects, kDimPart, &state, sizeof(state));
    return 1;
}

int DrawWipeBandsUI(int band, int width, int height, uint32_t page)
{
    const Bands state{int16_t(band), int16_t(width), int16_t(height), uint16_t(page)};
    ui_screens::link_mark(2, ui_screens::kScreenEffects, kBandsPart, &state, sizeof(state));
    return 1;
}

int DrawClosingCircleUI(int count, int start, int x, int y, int shift, uint32_t page)
{
    const Circle state{int16_t(count), int16_t(start), int16_t(x), int16_t(y), int16_t(shift), uint16_t(page)};
    ui_screens::link_mark(2, ui_screens::kScreenEffects, kCirclePart, &state, sizeof(state));
    return 1;
}

int DrawWipeAreaUI(const uint32_t* rect)
{
    int16_t xywh[4];
    std::memcpy(xywh, rect, sizeof(xywh));
    const Area state{xywh[0], int16_t(xywh[1] >= 256 ? xywh[1] - 256 : xywh[1]), xywh[2], xywh[3]};
    ui_screens::link_mark(7, ui_screens::kScreenEffects, kAreaPart, &state, sizeof(state));
    return 1;
}

}  // extern "C"
