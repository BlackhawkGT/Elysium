// What the screens draw at their marks, in the frame's 2D coordinates
#include "game_platform/drawing/frame_drawing.h"

#include "game_platform/text/game_text.h"

#include <algorithm>
#include <cmath>
#include <span>
#include <string_view>

using namespace ps1_gpu;

namespace game_display {

namespace {

void count_screen_shape()
{
    ++g_counts.flat;
    ++g_counts.screen_shapes;
}

// The most characters of a line of text a screen draws
constexpr size_t kLongestLine = 128;

}  // namespace

namespace ui {

float progress()
{
    return g_frame_progress;
}

bool frames_between()
{
    return g_frames_between;
}

uint32_t frame()
{
    return g_frames;
}

void drawing_mode(uint32_t command)
{
    g_draw_mode = g_effective_mode = command;
}

void sprite(float x, float y, int u, int v, int width, int height, uint32_t palette, uint32_t color, bool see_through)
{
    const uint32_t command = (kRectangle | kTextured | (see_through ? kSeeThrough : 0)) << 24;
    const uint32_t words[] = {command | (color & 0xFFFFFF), position(x, y),
                              uint32_t(u & 0xFF) | uint32_t(v & 0xFF) << 8 | palette << 16,
                              uint32_t(uint16_t(width)) | uint32_t(uint16_t(height)) << 16};
    add_rectangle(words, x, y, kRectangle | kTextured, x != std::floor(x) || y != std::floor(y));
    count_screen_shape();
}

void stretched_sprite(float left, float top, float right, float bottom, int u, int v, float texture_width,
                      float texture_height, uint32_t palette, uint32_t color)
{
    if (right <= left || bottom <= top) {
        return;
    }
    if (narrows(left, right)) {
        left = narrowed(left);
        right = narrowed(right);
    }
    add_quad((kPolygon | kFourCorners | kTextured) << 24 | (color & 0xFFFFFF), left, top, right, bottom, uint32_t(u),
             uint32_t(v), texture_width, texture_height, palette);
    count_screen_shape();
}

void text(float x, float y, std::u16string_view line, float size, float squeeze, uint32_t color)
{
    if (line.empty()) {
        return;
    }
    add_text(x, y, text_style(size, false, squeeze), color, 0, line.substr(0, kLongestLine));
}

void text(float x, float y, std::u16string_view line, const game_text::Style& style)
{
    if (line.empty()) {
        return;
    }
    add_text(x, y, text_style(style.size, style.weight == game_text::kBold, style.squeeze),
             with_top_byte(style.color, style.thicker), with_top_byte(style.border_color, style.border),
             line.substr(0, kLongestLine));
}

void area(float left, float top, float width, float height)
{
    // Some boxes are wider than the frame, and the chip's 10 bits for the right edge would wrap around to the left of
    // the text
    const float right = std::min(left + width, g_frame_left + g_frame_width);
    add_frame_area(left, right, int(std::floor(top)), int(std::ceil(top + height) - std::floor(top)));
}

void whole_area()
{
    add_frame_area(g_frame_left, g_frame_left + g_frame_width, 0, g_frame_height);
}

void shaded_rectangle(float left, float top, float right, float bottom, const uint32_t (&colors)[4], bool see_through)
{
    const bool narrow = narrows(left, right);
    if (narrow) {
        left = narrowed(left);
        right = narrowed(right);
    }
    renderer::Shape shape;
    shape.corner_count = 4;
    shape.blend = blend_of(see_through, g_effective_mode);
    const float x[] = {left, right, left, right}, y[] = {top, top, bottom, bottom};
    const bool exact = left != std::floor(left) || right != std::floor(right) || top != std::floor(top) ||
                       bottom != std::floor(bottom);
    for (int k = 0; k < 4; ++k) {
        shape.corners[k] =
            exact ? exact_corner(x[k], y[k], 1, colors[k]) : whole_corner(position(x[k], y[k]), colors[k]);
    }
    shape.depth.whole_pixels = !exact;
    add_shape_call(shape);
    count_screen_shape();
}

void shaded_triangle(const float (&corners)[6], const uint32_t (&colors)[3], bool see_through)
{
    float x[3] = {corners[0], corners[2], corners[4]};
    const float y[3] = {corners[1], corners[3], corners[5]};
    if (narrows(std::fmin(x[0], std::fmin(x[1], x[2])), std::fmax(x[0], std::fmax(x[1], x[2])))) {
        for (float& at : x) {
            at = narrowed(at);
        }
    }
    renderer::Shape shape;
    shape.blend = blend_of(see_through, g_effective_mode);
    for (int k = 0; k < 3; ++k) {
        shape.corners[k] = exact_corner(x[k], y[k], 1, colors[k]);
    }
    add_shape_call(shape);
    count_screen_shape();
}

void outlined_triangle(const float (&corners)[6], const uint32_t (&colors)[3], uint32_t outline)
{
    shaded_triangle(corners, colors, false);
    const bool narrow = narrows(std::fmin(corners[0], std::fmin(corners[2], corners[4])),
                                std::fmax(corners[0], std::fmax(corners[2], corners[4])));
    if (add_triangle_outline(corners, outline, narrow, true)) {
        count_screen_shape();
        return;
    }
    for (int i = 0; i < 3; ++i) {
        const int j = (i + 1) % 3;
        line(corners[2 * i], corners[2 * i + 1], corners[2 * j], corners[2 * j + 1], outline);
    }
}

void band(std::span<const float> inner, std::span<const float> outer, uint32_t color)
{
    const size_t corners = std::min({inner.size() / 2, outer.size() / 2, renderer::kBandCorners});
    float places[2][2 * renderer::kBandCorners];
    std::copy_n(inner.begin(), 2 * corners, places[0]);
    std::copy_n(outer.begin(), 2 * corners, places[1]);
    float left = places[1][0], right = left;
    for (size_t i = 1; i < corners; ++i) {
        left = std::fmin(left, places[1][2 * i]);
        right = std::fmax(right, places[1][2 * i]);
    }
    if (narrows(left, right)) {
        for (size_t i = 0; i < corners; ++i) {
            places[0][2 * i] = narrowed(places[0][2 * i]);
            places[1][2 * i] = narrowed(places[1][2 * i]);
        }
    }
    add_band(places[0], places[1], corners, color, true);
    count_screen_shape();
}

void line(float x0, float y0, float x1, float y1, uint32_t color)
{
    if (narrows(std::fmin(x0, x1), std::fmax(x0, x1))) {
        x0 = narrowed(x0);
        x1 = narrowed(x1);
    }
    renderer::Shape shape;
    shape.kind = renderer::ShapeKind::kLine;
    shape.corner_count = 2;
    shape.corners[0] = exact_corner(x0, y0, 1, color);
    shape.corners[1] = exact_corner(x1, y1, 1, color);
    add_shape_call(shape);
    count_screen_shape();
}

}  // namespace ui

}  // namespace game_display
