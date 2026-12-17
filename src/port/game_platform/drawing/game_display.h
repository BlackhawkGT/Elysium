#pragma once
// What the game draws, sent to the renderer with the frame's display and drawing settings and its ordering table
#include <stdint.h>

#ifdef __cplusplus
#include "game_platform/drawing/ps1_gpu.h"
#include "game_platform/prefix/drawing_hooks.h"
#include "renderer/drawing_list.h"

#include <span>
#include <string>
#include <string_view>

class GameRenderer;

namespace game_text {
struct Style;
}

// A corner's x and y as the PS1's drawing chip reads them from a packet's word, 11 bits each with a sign, whatever
// the game left above them
inline int packet_x(uint32_t word)
{
    return int32_t(word << 21) >> 21;
}
inline int packet_y(uint32_t word)
{
    return int32_t(word << 5) >> 21;
}

namespace game_display {

// Where the game's drawing goes; called once before the game starts
void connect(GameRenderer& renderer);

// Fits the game to a screen of this shape (its width and height in pixels, or any whole numbers that far apart), from
// the next frame the game builds. Wider than 4:3, the game is drawn narrower toward the middle and shown wider, with
// fades and backgrounds filling the screen.
void set_screen_shape(int width, int height);

// Parts of the PS1's look, off by default, which are wobbling whole-pixel 3D corners, textures without perspective,
// the PS1's drawing order without the depth test, fog in steps, the lock-on's ring and glows in 64 steps around, and
// colors cut off to the level below
void set_original_look(bool whole_pixel_corners, bool flat_textures, bool drawing_order, bool stepped_fog,
                  bool stepped_rings, bool cut_colors);

// Frames between the game's frames also look for the map a little past the screen's sides while the camera turns
void set_frames_between(bool on);

// F7 switches between them, and the drawing report compares the shapes made with the game's arithmetic with the game's
enum class SceneShapes { kGame, kRemadeExact, kRemade };
void set_scene_shapes(SceneShapes from);
SceneShapes scene_shapes();
const char* scene_shapes_name(SceneShapes from);

// Markers around 2D that scrolls a step each frame. kSlideBegin's low half says how far lower that was in the frame
// before, in 16ths of a pixel (higher below 0), so the frames between game frames can go on from there.
constexpr uint32_t kSlideBegin = 0x1D000000, kSlideEnd = 0x1E000000;
// The same for 2D that scrolls both ways. The word after kShiftBegin gives how far right (low half) and lower (high
// half) it lay in the frame before, in 16ths of a pixel, and kSlideEnd ends it.
constexpr uint32_t kShiftBegin = 0x1C000000;
// Around the minimap, the words after kMinimapBegin carrying its scroll and slide
constexpr uint32_t kMinimapBegin = 0x0C000000, kMinimapEnd = 0x0D000000;
// More commands the PS1 doesn't have. The first pair goes around a screen overlay, stretched instead of narrowed, the
// second around a part of the HUD kept to the side in the begin command's low bits, and the last is the screen ripple.
constexpr uint32_t kScreenOverlayBegin = 0x11000000, kScreenOverlayEnd = 0x12000000;
constexpr uint32_t kScreenSideBegin = 0x13000000, kScreenSideEnd = 0x14000000;
constexpr uint32_t kScreenRipple = SCREEN_RIPPLE_MARK;
// A screen drawn from the game's state at every frame, where this mark lies. Its low 16 bits say which screen, and
// the words after it carry the game's state as the frame was built.
constexpr uint32_t kUIMark = 0x0F000000;
// A piece of the game's text in sharp letters, where its first glyph would lie in the frame's list
constexpr uint32_t kMessageText = 0x0E000000;
// A line of text in sharp letters. Its low 16 bits count the words after it. Its colors carry the thicker strokes
// and the border's width in their top bytes, and the characters go two to a word, low half first.
constexpr uint32_t kTextLine = 0x1A000000;
constexpr uint32_t kTextPlace = 2, kTextStyle = 3, kTextColor = 4, kTextBorder = 5, kTextCharacters = 6;
// Its places and size in 16ths of a pixel, and its squeeze in 4096ths of the font's width
constexpr float kTextPixelSteps = 16, kTextSqueezeSteps = 4096;
constexpr uint32_t kTextSizeBits = 0x7FFF, kTextBold = 0x8000, kTextSqueezeShift = 16;
uint32_t text_style(float size, bool bold, float squeeze);
// A color with an amount in its top byte, in 256ths
uint32_t with_top_byte(uint32_t color, float amount);

// The PS1's drawing mode command, which the texture page and the other settings go under
constexpr uint32_t kDrawingMode = ps1_gpu::kSetDrawingMode << 24;

using renderer::kFrameHeight;
using renderer::kFrameWidth;

// What a screen draws at its mark, in the frame's 2D coordinates
namespace ui {
// Where the frame lies between the game frame before (0) and the game frame drawn (1); always 1 without frames
// between game frames
float progress();
bool frames_between();
// The game frame the frames show, numbered as the drawing report numbers them
uint32_t frame();
// Sets the texture page of the sprites after it, with the PS1's drawing mode command
void drawing_mode(uint32_t command);
// A sprite from the drawing mode's texture page, its colors scaled by `color` and narrowed like the game's 2D
void sprite(float x, float y, int u, int v, int width, int height, uint32_t palette, uint32_t color,
            bool see_through = false);
// The same image (`texture_width` x `texture_height` texels) stretched over a rectangle
void stretched_sprite(float left, float top, float right, float bottom, int u, int v, float texture_width,
                      float texture_height, uint32_t palette, uint32_t color);
// A rectangle shaded between its corners' colors, top left, top right, bottom left, bottom right, see-through if
// `see_through`
void shaded_rectangle(float left, float top, float right, float bottom, const uint32_t (&colors)[4],
                      bool see_through = false);
// A triangle shaded between its corners' colors (x and y of each corner in turn), see-through as the drawing mode says
void shaded_triangle(const float (&corners)[6], const uint32_t (&colors)[3], bool see_through);
// The same, opaque, with an outline a pixel wide along its edges, as the game outlines its arrows
void outlined_triangle(const float (&corners)[6], const uint32_t (&colors)[3], uint32_t outline);
// The band of one color between two closed outlines of as many corners each, up to 8 (x and y of each in turn).
// Each pixel on its edges takes the share of it the band covers, so draw it over whatever it borders.
void band(std::span<const float> inner, std::span<const float> outer, uint32_t color);
// A line one pixel thick from one corner to the other, both ends drawn, as the PS1 draws its lines
void line(float x0, float y0, float x1, float y1, uint32_t color);
// A line of sharp letters, its baseline starting at (x, y), its letters `squeeze` as wide as the font has them
void text(float x, float y, std::u16string_view line, float size, float squeeze, uint32_t color);
void text(float x, float y, std::u16string_view line, const game_text::Style& style);
// What is drawn after this shows only inside the rectangle, until whole_area()
void area(float left, float top, float width, float height);
void whole_area();
}  // namespace ui

// Wraps what was linked at `table_place` since it held `before` between `begin_command` and `end_command`
void wrap_run(uint32_t* table_place, uint32_t before, uint32_t begin_command, uint32_t end_command, const uint32_t* words,
              size_t count);

// Whether the game lays out a shape or queued glow of the frame drawn on the screen (HookFixedOnScreen)
bool fixed_on_screen(const void* shape);

// Writes a report of the drawing to this file, with every packet the game sent and how it was drawn (F11). It covers
// the next frames, and the last seconds before them when `before` is set.
void write_drawing_report(const std::string& path, int frames, bool before);

// What I should've done at the start to begin with; debug window
struct DrawingStats {
    int solid_3d = 0, see_through_3d = 0, flat = 0, batches = 0;
    double converting_ms = 0, rendering_ms = 0;
    bool card_timed = false;
    double card_3d_ms = 0, card_2d_ms = 0, card_other_ms = 0, card_window_ms = 0;
    unsigned frame = 0;  // the frame drawn, numbered as the drawing report numbers them
};
const DrawingStats& last_frame_stats();
// The drawing thread's time for the last frame shown, for the stats and the drawing report
void note_rendering_time(double ms);
// The graphics card times its work while this is on, as it does while a drawing report is written
void time_graphics_card(bool on);
// While on, the first frame drawn for each game frame leaves a fingerprint of its calls to the renderer for
// Elysium --trace, to compare builds by drawing
void fingerprint_frames(bool on);
uint64_t frame_fingerprint();
// The first frame drawn for the next game frame writes its calls to the renderer to this file, a line each, to compare
// two builds
void write_drawing_calls(const std::string& path);


// A place in the shown area (PS1 pixels from its top left) in the frame's 2D coordinates, before narrowing
void display_to_frame(float& x, float& y);
// The 16-bit pixel last loaded at (x, y), such as a texel of the font page
uint16_t uploaded_pixel(int x, int y);

}  // namespace game_display

extern "C" {
#endif

// The drawing settings with the frame's clear (a DRAWENV), as the PS1 library's PutDrawEnv takes them
void PutDrawEnv(const void* drawing);
int DisplayShown(void);
struct DrawBuffer;
// Draws a game frame's draw buffer, once for each frame. `again` is set after the first, and `progress` says where
// the frame lies between the game frame before (0) and this one (1).
void DrawFrame(const struct DrawBuffer* buffer, int again, float progress);
int FrameDrawsNothing(const struct DrawBuffer* buffer);
// Starts a frame's drawing. What the game noted while building the frame becomes the frame's. A frame the game froze
// the display for isn't drawn but starts too, so that its notes don't run into the next frame's.
void BeginFrameDraws(void);
// The start of the game's building of a frame, which is drawn for the screen's shape it is built for
void BeginFrameBuild(void);
// Notes in the drawing report a frame that isn't drawn, one the game froze the display for or one with nothing in it
void ReportFrameNotDrawn(int frozen);
// The stage and area (stage << 8 | area) the frame being built is in, given before BeginFrameDraws, so the first
// frames in another area don't move between frames.
void FIFrameArea(unsigned area);
// Where the frame being built starts writing its packets
void FIFrameStart(const void* packets);

#ifdef __cplusplus
}
#endif
