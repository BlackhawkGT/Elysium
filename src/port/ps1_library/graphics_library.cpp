// The PS1's drawing library, answered by the game's display and the renderer
#include "game_platform/drawing/frame_drawing.h"
#include "game_platform/drawing/ps1_gpu.h"
#include "game_platform/game_prefix.h"

#include <algorithm>
#include <cstdint>

extern "C" {
#include "libetc.h"
#include "libgpu.h"
#include "draw_env.h"
}

namespace {

// The PS1's fill of an area with a color, which ignores the drawing area and offset and takes whole columns of 16
// pixels
void add_fill(renderer::List& list, int x, int y, int width, int height, uint32_t color)
{
    list.clear({x & 0x3F0, y & 0x1FF, ((width & 0x3FF) + 15) & ~15, height & 0x1FF}, color);
}

bool g_display_shown = true;

// A copy and a fill outside the frame's drawing, in order with it
renderer::List g_alone;

void copy_to_place(const ScreenRect& rect, int x, int y)
{
    g_alone.erase();
    game_display::add_copy(g_alone, rect.x, rect.y, rect.w, rect.h, x, y);
    game_display::g_renderer->draw(g_alone);
}

// 0x80072D60, 0 for NTSC and 1 for PAL, which the game sets to 0 at startup
int32_t g_video_mode = 0;

// 0x80062408
uint32_t offset_word(int16_t x, int16_t y)
{
    return ps1_gpu::kSetDrawingOffset << 24 | uint32_t(y & 0x7FF) << 11 | uint32_t(x & 0x7FF);
}

// The texture window's size is kept as a mask, so only 8, 16, 32, 64, 128 and 256 make sense
uint32_t texture_window_word(const RECT* window)
{
    if (window == nullptr) {
        return 0;
    }
    return ps1_gpu::kSetTextureWindow << 24 | uint32_t((window->y & 0xFF) >> 3) << 15 |
           uint32_t((window->x & 0xFF) >> 3) << 10 | uint32_t((-window->h & 0xFF) >> 3) << 5 |
           uint32_t((-window->w & 0xFF) >> 3);
}

}  // namespace

extern "C" {

// 0x800592F8. Returns the mode it replaces.
long SetVideoMode(long mode)
{
    const int32_t previous = g_video_mode;
    // The mode is a 32-bit word on the PS1, whatever size long has
    g_video_mode = int32_t(mode);
    return previous;
}

// 0x8005930C
int GetVideoMode()
{
    return g_video_mode;
}

// 0x80063B88. Drawing to the area at (x, y) of the given size, with dithering and no texture window or clear. The
// shown area is allowed only when the height fits on one field, 256 lines for NTSC and 288 for PAL.
DRAWENV* SetDefDrawEnv(DRAWENV* environment, int x, int y, int width, int height)
{
    environment->clip.x = int16_t(x);
    environment->clip.y = int16_t(y);
    environment->clip.w = int16_t(width);
    environment->clip.h = int16_t(height);
    environment->tw.x = 0;
    environment->tw.y = 0;
    environment->tw.w = 0;
    environment->tw.h = 0;
    environment->r0 = 0;
    environment->g0 = 0;
    environment->b0 = 0;
    environment->dtd = 1;
    environment->dfe = height < (GetVideoMode() == 0 ? 257 : 289);
    environment->ofs[0] = int16_t(x);
    environment->ofs[1] = int16_t(y);
    environment->tpage = uint16_t(ps1_gpu::k4BitColors | ps1_gpu::texture_page(640, 0));
    environment->isbg = 0;
    return environment;
}

// 0x80063C48. Showing the area at (x, y) of the given size, in 15-bit color, not interlaced.
DISPENV* SetDefDispEnv(DISPENV* environment, int x, int y, int width, int height)
{
    environment->disp.x = int16_t(x);
    environment->disp.y = int16_t(y);
    environment->disp.w = int16_t(width);
    environment->disp.h = int16_t(height);
    environment->screen.x = 0;
    environment->screen.y = 0;
    environment->screen.w = 0;
    environment->screen.h = 0;
    environment->isrgb24 = 0;
    environment->isinter = 0;
    environment->pad1 = 0;
    environment->pad0 = 0;
    return environment;
}

DISPENV* PutDispEnv(DISPENV* environment)
{
    game_display::g_renderer->set_display_area(
        {environment->disp.x, environment->disp.y, environment->disp.w, environment->disp.h});
    return environment;
}

void PutDrawEnv(const void* drawing)
{
    using namespace game_display;
    const auto* env = static_cast<const DRAWENV*>(drawing);
    g_offset_x = env->ofs[0];
    g_offset_y = env->ofs[1];
    g_frame_top = env->clip.y;
    g_frame_height = env->clip.h;
    g_frame_left = float(env->clip.x - env->ofs[0]);
    g_frame_width = float(env->clip.w);
    g_frame_cleared = env->isbg != 0;
    g_calls.erase();
    // A frame larger than 320 x 240 is shown on the same screen, with more of its pixels to each of the screen's
    g_calls.frame({uint16_t(env->clip.x), uint16_t(env->clip.y), uint16_t(env->clip.w), uint16_t(env->clip.h)},
                  std::max(env->clip.w / renderer::kFrameWidth, 1) & 0xFF,
                  std::max(env->clip.h / renderer::kFrameHeight, 1) & 0xFF);
    add_drawing_area(env->clip.x, env->clip.y, env->clip.w, env->clip.h);
    set_drawing_offset(offset_word(env->ofs[0], env->ofs[1]));
    g_draw_mode = g_effective_mode = _get_mode(env->dfe, env->dtd, env->tpage);
    if (env->isbg) {
        add_fill(g_calls, env->clip.x, env->clip.y, env->clip.w, env->clip.h,
                 env->r0 | uint32_t(env->g0) << 8 | uint32_t(env->b0) << 16);
    }
    // DrawFrame sends these with the frame's own calls
}

// 0x80061D90. Sets only the word count in the packet's first word and leaves its link alone.
void SetDrawArea(DR_AREA* packet, RECT* area)
{
    MinimapDrawArea(area->x, area->w);
    setlen(packet, 2);
    packet->code[0] = ps1_gpu::area_corner_word(ps1_gpu::kSetAreaTopLeft, area->x, area->y);
    packet->code[1] = ps1_gpu::area_corner_word(ps1_gpu::kSetAreaBottomRight, int16_t(area->x + area->w - 1),
                                                int16_t(area->y + area->h - 1));
}

// 0x80061E10. Sets only the word count in the packet's first word, and a second command word that does nothing.
void SetDrawOffset(DR_OFFSET* packet, unsigned short* offset)
{
    setlen(packet, 2);
    packet->code[0] = offset_word(int16_t(offset[0]), int16_t(offset[1]));
    packet->code[1] = 0;
}

// 0x80063D28. Sets only the word count in the packet's first word.
void SetDrawTPage(DR_TPAGE* packet, int drawOnDisplay, int dither, int tpage)
{
    setDrawTPage(packet, drawOnDisplay, dither, tpage);
}

// 0x80063DB8. Sets only the word count, and with no window a second command word that does nothing.
void SetDrawMode(DR_MODE* mode, int dfe, int dtd, int texturePage, RECT* window)
{
    setlen(mode, 2);
    mode->code[0] = _get_mode(dfe, dtd, texturePage);
    mode->code[1] = texture_window_word(window);
}

// 0x80063C88. The texture page word for color mode format (0 for 4-bit, 1 for 8-bit, 2 for 15-bit), blend mode
// blend and the page's place in video memory.
uint16_t GetTPage(int format, int blend, int x, int y)
{
    return uint16_t(getTPage(format, blend, x, y));
}

// 0x80063CC8. The palette word for a palette at (x, y) in video memory, x in steps of 16 pixels.
uint16_t GetClut(int x, int y)
{
    return uint16_t(getClut(x, y));
}

// 0x80063D58. A packet that copies the rectangle in rect to (x, y). A width or height of 0 makes the count 0, so it
// sends nothing.
void SetDrawMove(DR_MOVE* packet, RECT* rect, int x, int y)
{
    const int count = rect->w == 0 || rect->h == 0 ? 0 : 5;
    packet->code[0] = ps1_gpu::kClearTextureCache << 24;
    packet->code[1] = ps1_gpu::kCopyRectangle << 24;
    setlen(packet, count);
    packet->code[2] = uint16_t(rect->x) | uint32_t(uint16_t(rect->y)) << 16;
    packet->code[3] = uint32_t(y) << 16 | (uint32_t(x) & 0xFFFF);
    packet->code[4] = uint16_t(rect->w) | uint32_t(uint16_t(rect->h)) << 16;
}

// 0x80063CE8. Puts packet first in the list that starts at orderingTable, keeping the low 24 bits of each address.
void AddPrim(void* orderingTable, void* packet)
{
    addPrim(orderingTable, packet);
}

// The PS1 library's ClearOTagR. Each place of an ordering table leads to the one before it, and the first to the end.
// The places are 4 bytes, though the library declares them unsigned long, which is 8 bytes on some systems.
unsigned long* ClearOTagR(unsigned long* ordering_table, int count)
{
    uint32_t* place = reinterpret_cast<uint32_t*>(ordering_table) + count - 1;
    for (; count > 1; --count, --place) {
        *place = PACKET_LINK(place - 1);
    }
    *place = PACKET_LIST_END;
    return ordering_table;
}

// The PS1 library's calls for the drawing chip. Each command runs as it comes, so the library's queue is always empty
// and DrawSync has nothing to wait for.
int DrawSync(int)
{
    return 0;
}

int LoadImage(RECT* rect, unsigned long* pixels)
{
    game_display::g_renderer->upload({rect->x, rect->y, rect->w, rect->h}, reinterpret_cast<const uint16_t*>(pixels));
    return 0;
}

int LoadImage2(RECT* rect, unsigned long* pixels)
{
    game_display::g_renderer->upload({rect->x, rect->y, rect->w, rect->h}, reinterpret_cast<const uint16_t*>(pixels));
    return 0;
}

int StoreImage2(RECT* rect, unsigned long* pixels)
{
    game_display::g_renderer->read_back({rect->x, rect->y, rect->w, rect->h}, reinterpret_cast<uint16_t*>(pixels));
    return 0;
}

int MoveImage(ScreenRect* rect, int x, int y)
{
    copy_to_place(*rect, x, y);
    return 0;
}

int MoveImage2(ScreenRect* rect, int x, int y)
{
    copy_to_place(*rect, x, y);
    return 0;
}

int ClearImage(ScreenRect* rect, uint8_t red, uint8_t green, uint8_t blue)
{
    g_alone.erase();
    add_fill(g_alone, rect->x, rect->y, rect->w, rect->h, red | uint32_t(green) << 8 | uint32_t(blue) << 16);
    game_display::g_renderer->draw(g_alone);
    return 0;
}

void SetDispMask(int enabled)
{
    g_display_shown = enabled != 0;
}

int DisplayShown()
{
    return g_display_shown;
}

// The drawing starts clean and each frame finishes before the next, so a reset has nothing to stop
int ResetGraph(int)
{
    return 0;
}

int ResetCallback()
{
    return 0;
}

int StopCallback()
{
    return 0;
}

// The game's function counting screen refreshes for its main loop's wait is never called, since the frame's pacing
// replaces it
int VSyncCallback(void (*)())
{
    return 0;
}

}  // extern "C"
