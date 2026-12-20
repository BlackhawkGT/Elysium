#pragma once
// What the drawing's files and the PS1 library's drawing calls share about the frame being drawn
#include "game_platform/debug/drawing_report.h"
#include "game_platform/drawing/game_display.h"
#include "renderer/game_renderer.h"

#include <cstdint>
#include <set>
#include <string>
#include <string_view>

namespace game_display {

extern GameRenderer* g_renderer;
extern renderer::List g_calls;
// The last drawing-mode command, with the texture page of sprites drawn as shapes
extern uint32_t g_draw_mode;
// The drawing mode in effect on the PS1, for shapes drawn out of the game's order
extern uint32_t g_effective_mode;
// The PS1's drawing offset, which it adds to the corners of what is drawn
extern int g_drawing_offset_x, g_drawing_offset_y;

// For widescreen, everything is drawn narrower by this much toward the middle of the frame (4:3 on 16:9 is 0.75).
// Whatever covers the frame's whole width stays as wide as the frame.
extern float g_narrow;
// The same as parts of so many, which a narrowed sprite's texels are counted with
extern int g_narrow_to, g_narrow_of;
extern bool g_screen_overlay;  // a screen overlay is stretched over the whole screen instead of narrowed
// A part of the HUD that keeps to one side keeps its shape, with its distance from that side as at 4:3
extern int g_screen_side;  // 0 for none, 1 for the left side, 2 for the right side

extern float g_frame_left, g_frame_width;  // the frame's drawing area, in the packets' coordinates
extern float g_offset_x, g_offset_y;       // and where the packets' coordinates start among the game's places
extern int g_frame_top;                    // the line where the frame starts
extern int g_frame_height;
extern bool g_frame_cleared;  // its drawing settings clear its area first
extern bool g_frames_between;
extern float g_frame_progress;  // from the frame before (0) to the frame drawn (1)
extern uint32_t g_frames;      // the game frame drawn, numbered as in the drawing report

extern bool g_whole_pixel_corners;  // the PS1's wobbling 3D
extern bool g_depth_test;
extern bool g_smooth_fog;
extern bool g_cut_colors;
extern bool g_flat_textures;
extern SceneShapes g_scene_shapes;

// The unfaded palettes of the map's fogged polygons, which the fog's color is measured from, reset with each area's
// fog table
extern std::set<uint32_t> g_fog_palettes;
// Whether the area has the smooth fog. Areas with a black far color keep the game's palettes, since the palettes beside
// a palette there are often other textures'.
extern bool g_area_fog;
// The smooth fog's color and how far toward it each of the 8 steps goes
extern float g_fog_color[3], g_fog_strengths[8];

// The drawing report's notes of the game frame drawn, while its first frame is drawn
extern drawing_report::FrameNotes* g_notes;
// Who drew the packets noted last, so that each is said once for a run
extern int g_noted_item;
extern const void* g_noted_turn;
extern std::string g_noted_writer;
// The frame's counts, for the report and the debug window
extern drawing_report::Counts g_counts;
// The graphics card's time for each kind of work, for the frame before
extern GameRenderer::CardTimes g_card_times;

inline uint32_t position(float x, float y)
{
    // Rounded half away from zero, as lround() does. The fraction of a float this size is exact.
    auto whole = [](float value) {
        const float kept = value < -32768.0f ? -32768.0f : value < 32767.0f ? value : 32767.0f;
        const int truncated = int(kept);
        const float fraction = kept - float(truncated);
        return uint16_t(int16_t(truncated + (fraction >= 0.5f ? 1 : 0) - (fraction <= -0.5f ? 1 : 0)));
    };
    return uint32_t(whole(x)) | uint32_t(whole(y)) << 16;
}

// The PS1's drawing offset command (0xE5), 11 bits each way with a sign
inline void set_drawing_offset(uint32_t command)
{
    g_drawing_offset_x = int32_t(command << 21) >> 21;
    g_drawing_offset_y = int32_t(command << 10) >> 21;
}

// A corner the game gave in whole pixels, as the PS1 reads the 11 bits each way of its packet's word
inline renderer::Corner whole_corner(uint32_t position, uint32_t color)
{
    renderer::Corner corner;
    corner.x = float(packet_x(position) + g_drawing_offset_x);
    corner.y = float(packet_y(position) + g_drawing_offset_y);
    corner.color = color & 0xFFFFFF;
    return corner;
}

inline renderer::Corner exact_corner(float x, float y, float distance, uint32_t color)
{
    renderer::Corner corner;
    corner.x = x + float(g_drawing_offset_x);
    corner.y = y + float(g_drawing_offset_y);
    corner.distance = distance;
    corner.color = color & 0xFFFFFF;
    return corner;
}

// A see-through shape's blend by the semi-transparency mode in bits 5 and 6 of a texture page or drawing mode
inline uint8_t blend_of(bool see_through, uint32_t mode)
{
    return see_through ? uint8_t(1 + ((mode >> 5) & 3)) : 0;
}

// The PS1's copy from one place to another, its size taken in 10 bits across and 9 down, where 0 is the most
inline void add_copy(renderer::List& list, int from_x, int from_y, int width, int height, int to_x, int to_y)
{
    list.copy({from_x & 0x3FF, from_y & 0x1FF, ((width - 1) & 0x3FF) + 1, ((height - 1) & 0x1FF) + 1}, to_x & 0x3FF,
              to_y & 0x1FF);
}

// A shape is narrowed for widescreen unless it covers the frame's whole width
inline bool narrows(float left, float right)
{
    return g_narrow != 1.0f && !g_screen_overlay && !(left <= g_frame_left && right >= g_frame_left + g_frame_width);
}

// The place across that shapes are narrowed toward
inline float narrowed_toward()
{
    return g_screen_side == 1   ? g_frame_left
           : g_screen_side == 2 ? g_frame_left + g_frame_width
                                : g_frame_left + g_frame_width / 2;
}

inline float narrowed(float x)
{
    // The float nearest the exact place, so the renderer can tell which parts of a PS1 pixel it lies on
    const float toward = narrowed_toward();
    return float(double(toward) + double(x - toward) * g_narrow_to / g_narrow_of);
}

// The drawing area, less trim_left and trim_right 256ths of a pixel at its sides
void add_drawing_area(int x, int y, int width, int height, int trim_left = 0, int trim_right = 0);
// The drawing area from a rectangle in the frame's 2D coordinates, narrowed with what is drawn in it
void add_frame_area(float left, float right, int top, int height);
void add_shape_call(const renderer::Shape& shape);
// A rectangle drawn as a four-cornered shape, as narrowed and half-size sprites are. `command` is the PS1's for a
// four-cornered shape with its color, textured from the drawing mode's page.
void add_quad(uint32_t command, float left, float top, float right, float bottom, uint32_t u, uint32_t v,
              float texture_width, float texture_height, uint32_t palette, float distance = 1,
              renderer::DepthSettings depth = {});
// A rectangle (0x60-0x7F) at (x, y), a tile or a sprite from the texture page of the drawing mode. Narrowed for
// widescreen or with a fractional `size`, it is a four-cornered shape, since the PS1's rectangles can't be scaled.
void add_rectangle(const uint32_t* words, float x, float y, uint32_t code, bool precise, float distance = 1,
                   renderer::DepthSettings depth = {}, const float* size = nullptr);
// ui::band's drawing, with smooth edges or as hard as the PS1's
void add_band(const float* inner, const float* outer, size_t corners, uint32_t color, bool smooth);
// An arrow's outline, which the game draws as a line through its triangle's corners, as a band a pixel wide along the
// edges, so the tips don't split at a higher resolution. False for a triangle without area.
bool add_triangle_outline(const float* corners, uint32_t color, bool narrow, bool smooth);
// A line of text narrows as a whole. `style` is the size, weight and squeeze word of a text line mark (kTextLine),
// `color` and `border` its colors with the thicker strokes and the border's width in their top bytes.
void add_text(float x, float y, uint32_t style, uint32_t color, uint32_t border, std::u16string_view characters);

// The map's view for a screen this many times as wide as the PS1's
void set_map_view_width(float wider);

// A frame the game built but didn't draw, and what the screen shows meanwhile
void report_not_drawn(const char* why);
void report_frame_start(bool again, float progress);
void report_frame_end();
// The frame's numbers for the debug window, with the processor's time since `started`
void note_frame_stats(uint64_t started);

}  // namespace game_display
