// The message boxes' windows, the hand beside a choice and the waiting arrow (DrawMessageBoxes,
// DrawMessageBoxCursors), and the mouse on their text
#include "game_platform/screens/ui_screens.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/game_frame.h"
#include "game_platform/game_prefix.h"
#include "game_platform/screens/menu_look.h"
#include "game_platform/text/message_text.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

extern "C" {
#include "colors.h"
#include "message_window.h"
#include "controller.h"
#include "frame_counter.h"
#include "game_macros.h"
#include "message_flags.h"
#include "message_data.h"
#include "message_frame_data.h"
#include "flutter_weapon_stats.h"
#include "message_functions.h"
#include "texture_pages.h"
}

namespace {

enum Part { kWindow = 1, kCursors };

constexpr int kBoxes = MESSAGE_WINDOW_COUNT;

// How many times the game put each box's window somewhere at once, which doesn't go on smoothly between frames
std::array<uint16_t, kBoxes> g_jumps{};

struct WindowState {
    int16_t x = 0, y = 0, width = 0, height = 0;
    uint8_t box = 0;
    uint8_t style = 0;   // the frame's look (the window's open style's upper half)
    uint8_t framed = 0;
    uint8_t text = 0;  // shows only inside the frame
    uint16_t jumps = 0;
};

struct CursorState {
    uint8_t box = 0;
    uint8_t arrow = 0;
    uint8_t hand = 0;
    uint8_t arrow_step = 0;  // which of the arrow's 6 images
    int16_t arrow_x = 0, arrow_y = 0;
    int16_t hand_x = 0, hand_y = 0;  // where the hand stands, before its sway
    uint16_t counter = 0;            // the game's frame counter, which sets the sway
    uint16_t palette = 0;
    uint8_t u = 0;  // the hand's image, white or dark in a light window
    uint16_t jumps = 0;
    int8_t sway[16] = {};
};

std::array<ui_screens::FrameStates<WindowState>, kBoxes> g_windows;
std::array<ui_screens::FrameStates<CursorState>, kBoxes> g_cursors;

struct Point {
    float x, y;
};

void triangle(Point a, Point b, Point c, uint32_t edge, uint32_t middle, bool see_through)
{
    const float corners[6] = {a.x, a.y, b.x, b.y, c.x, c.y};
    const uint32_t colors[3] = {edge, edge, middle};
    game_display::ui::shaded_triangle(corners, colors, see_through);
}

// An eight-sided window as DrawBlueMessageFrame, DrawSolidMessageFrame, DrawShadedMessageFrame, DrawThinMessageFrame
// and DrawDarkBlueMessageFrame draw styles 0 to 4, or with smaller corners as DrawBevelBox draws style 4
void draw_frame(float x, float y, float width, float height, int style, bool bevel = false)
{
    namespace ui = game_display::ui;
    if (style == 2) {
        const uint32_t colors[4] = {g_messageFrameColors.topLeft, g_messageFrameColors.topRight,
                                    g_messageFrameColors.bottomLeft, g_messageFrameColors.bottomRight};
        ui::shaded_rectangle(x, y, x + width, y + height, colors);
        return;
    }
    if (style > 4) {
        style = 3;
    }
    const float cut = style == 3 || bevel ? 2.0f : 3.0f;
    Point c[9];
    // The game halves the size in whole pixels
    const float half_width = width == std::floor(width) ? std::floor(width / 2) : width / 2;
    const float half_height = height == std::floor(height) ? std::floor(height / 2) : height / 2;
    c[8] = {x + half_width, y + half_height};
    // The slants run through the middle of the steps of the pixels the PS1 fills, as the rings do, so they meet
    c[0] = {x, y + cut + 0.5f};
    c[1] = {x + cut + 0.5f, y};
    c[2] = {x + width - cut - 0.5f, y};
    c[3] = {x + width, y + cut + 0.5f};
    c[4] = {x + width, y + height - cut + 0.5f};
    c[5] = {x + width - cut + 0.5f, y + height};
    c[6] = {x + cut - 0.5f, y + height};
    c[7] = {x, y + height - cut + 0.5f};
    const bool see_through = style == 0 || style == 4;
    const uint32_t edge = style == 0 ? 0x603030 : style == 4 ? 0x301818 : 0x504048;
    const uint32_t middle = style == 0 ? 0x181010 : style == 4 ? 0x0C0808 : 0x504048;
    const uint32_t settings =
        style == 3 ? SUB_SCREEN_TEXTURE_PAGE : see_through ? ps1_gpu::kDither | ps1_gpu::kHalfBlend : 0;
    ui::drawing_mode(game_display::kDrawingMode | settings);
    // The filling goes on in its edge's color to the middle of the first ring, whose smooth inner edge lies over it
    const Point under[8] = {{c[0].x - 0.5f, c[0].y}, {c[1].x - 0.5f, c[1].y}, {c[2].x + 0.5f, c[2].y},
                            {c[3].x + 0.5f, c[3].y}, {c[4].x + 0.5f, c[4].y}, {c[5].x, c[5].y + 0.5f},
                            {c[6].x, c[6].y + 0.5f}, {c[7].x - 0.5f, c[7].y}};
    for (int i = 0; i < 8; ++i) {
        const int next = (i + 1) & 7;
        // The game draws the see-through ones twice
        for (int times = see_through ? 2 : 1; times > 0; --times) {
            triangle(c[i], c[next], c[8], edge, middle, see_through);
            triangle(c[i], c[next], under[i], edge, edge, see_through);
            triangle(under[i], c[next], under[next], edge, edge, see_through);
        }
    }
    // The edge `out` pixels out from the inside of the game's first ring of lines, which runs a pixel left of the
    // window, along its first row and just past its right and bottom edges
    auto outline = [&](float out, Point (&corners)[8]) {
        corners[0] = {x - out, y + cut + 0.5f};
        corners[1] = {x + cut - 0.5f, y + 1 - out};
        corners[2] = {x + width - cut + 0.5f, y + 1 - out};
        corners[3] = {x + width + out, y + cut + 0.5f};
        corners[4] = {x + width + out, y + height - cut + 0.5f};
        corners[5] = {x + width - cut + 0.5f, y + height + out};
        corners[6] = {x + cut - 0.5f, y + height + out};
        corners[7] = {x - out, y + height - cut + 0.5f};
    };
    const uint32_t style_3_rings[] = {0x584830, 0x584830};
    const uint32_t* const rings = style == 3 ? style_3_rings
                                  : bevel    ? g_bevelBoxBorderColors.colors
                                             : g_messageBoxBorderColors.colors;
    const int ring_count = style == 3 || bevel ? 2 : 3;
    // Each ring covers the pixels of one of the game's rings of lines and goes on to the middle of the next, which
    // lies over it
    Point inner[8], outer[8];
    for (int k = 0; k < ring_count; ++k) {
        outline(float(k), inner);
        outline(k + 1 < ring_count ? float(k) + 1.5f : float(k + 1), outer);
        ui::band({&inner[0].x, 16}, {&outer[0].x, 16}, rings[k]);
    }
}

void draw_window(const uint32_t* words, size_t count)
{
    WindowState state;
    if (!ui_screens::read_state(state, words, count)) {
        return;
    }
    if (state.box >= kBoxes) {
        return;
    }
    ui_screens::FrameStates<WindowState>& states = g_windows[state.box];
    states.take(state);
    const WindowState& now = states.now();
    const WindowState& then = states.before().jumps == now.jumps ? states.before() : now;
    const float t = game_display::ui::progress();
    const float x = ui_screens::between(then.x, now.x, t), y = ui_screens::between(then.y, now.y, t);
    const float width = ui_screens::between(then.width, now.width, t);
    const float height = ui_screens::between(then.height, now.height, t);
    if (now.framed && width > 0 && height > 0) {
        draw_frame(x, y, width, height, now.style);
    }
    // The text after it shows only inside the frame, as DrawMessageBoxes cuts it
    if (now.text) {
        if (width <= 3 || y <= 3) {
            game_display::ui::area(x + 1, y + 3, 0, 0);
        } else {
            game_display::ui::area(x + 1, y + 3, width - 2, height - 3);
        }
    }
}

void draw_cursors(const uint32_t* words, size_t count)
{
    namespace ui = game_display::ui;
    CursorState state;
    if (!ui_screens::read_state(state, words, count)) {
        return;
    }
    if (state.box >= kBoxes) {
        return;
    }
    ui_screens::FrameStates<CursorState>& states = g_cursors[state.box];
    states.take(state);
    const CursorState& now = states.now();
    const bool goes_on = states.before().jumps == now.jumps && states.before().hand;
    const CursorState& then = goes_on ? states.before() : now;
    const float t = ui::progress();
    if (now.hand) {
        const float x =
            ui_screens::between(then.hand_x, now.hand_x, t) + ui_screens::hand_sway(now.sway, now.counter, t);
        const float y = ui_screens::between(then.hand_y, now.hand_y, t);
        ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::texture_page(960, 256));
        ui::sprite(x, y, now.u, 144, 12, 12, now.palette, COLOR_NEUTRAL);
    }
    if (now.arrow) {
        ui::drawing_mode(game_display::kDrawingMode | INTERFACE_TEXTURE_PAGE);
        ui::sprite(now.arrow_x, now.arrow_y, 152 + now.arrow_step * 8, 128, 8, 8, 0x7FD0, COLOR_NEUTRAL);
    }
}

}  // namespace

namespace message_box_ui {

void draw_bevel_box(float x, float y, float width, float height)
{
    draw_frame(x, y, width, height, 4, true);
}

void draw(int part, const uint32_t* state, size_t words)
{
    switch (part) {
    case kWindow:
        draw_window(state, words);
        break;
    case kCursors:
        draw_cursors(state, words);
        break;
    }
}

std::string describe(int part, const uint32_t* state, size_t words)
{
    char text[160];
    if (WindowState s; part == kWindow && ui_screens::read_state(s, state, words)) {
        std::snprintf(text, sizeof(text),
                      "message box %d's window at (%d, %d), %d x %d, style %d%s, drawn at every frame",
                      s.box, s.x, s.y, s.width, s.height, s.style, s.framed ? "" : " (not shown)");
        return text;
    }
    if (CursorState s; part == kCursors && ui_screens::read_state(s, state, words)) {
        std::snprintf(text, sizeof(text), "message box %d's%s%s, drawn at every frame", s.box,
                      s.hand ? " hand beside its choice" : "", s.arrow ? " arrow waiting for a button" : "");
        return text;
    }
    return "a part of a message box, drawn at every frame from the game's state";
}

}  // namespace message_box_ui

extern "C" int MessageBoxWantsPointer(void)
{
    const bool playing = PlayerHasControl() != 0;
    for (const MessageWindow& box : g_messageBoxes) {
        // a question, or text shown (typing, or waiting for a button) while the player doesn't control MegaMan
        if ((box.flags & MSGWIN_CHOICE) || ((box.flags & 0xF0) && (box.flags & 2) && !playing)) {
            return 1;
        }
    }
    return 0;
}

extern "C" void MessageBoxJumped(const void* window)
{
    const int box = static_cast<const MessageWindow*>(window)->index;
    if (box >= 0 && box < kBoxes) {
        ++g_jumps[size_t(box)];
    }
}

extern "C" void MessageBoxesJumped(void)
{
    for (const MessageWindow& window : g_messageBoxes) {
        MessageBoxJumped(&window);
    }
}

namespace {
// Each box's text scroll and the frame counter when it was last drawn
std::array<int16_t, kBoxes> g_scroll_before{};
std::array<uint16_t, kBoxes> g_counter_before{};
std::array<uint16_t, kBoxes> g_scroll_jumps{};
bool g_text_slides = false;
}  // namespace

extern "C" void BeginMessageBoxText(const void* box)
{
    const MessageWindow& window = *static_cast<const MessageWindow*>(box);
    // Only a box with its own frame, so text in a panel the screen draws stays where the game puts it
    if (window.flags & (MSGWIN_OPEN | MSGWIN_ANIMATED)) {
        message_text::begin_window(window.x, window.boxPos.x, window.boxPos.x + window.boxSize.w, window.rows);
    }
    g_text_slides = false;
    if (window.index < 0 || window.index >= kBoxes) {
        return;
    }
    const size_t i = size_t(window.index);
    // FB 0D scrolls a page out 4 pixels a frame, then puts the next page's text at the top at once
    const int lower = g_scroll_before[i] - window.scrollY;
    if (g_scroll_jumps[i] == g_jumps[i] && uint16_t(g_frameCounter - g_counter_before[i]) == 1 && lower != 0) {
        BeginScrollSlide(menu_look::layer(window.layer), lower * 16);
        g_text_slides = true;
    }
    g_scroll_before[i] = window.scrollY;
    g_counter_before[i] = g_frameCounter;
    g_scroll_jumps[i] = g_jumps[i];
}

extern "C" void EndMessageBoxText(void)
{
    message_text::end_window();
    if (g_text_slides) {
        EndScrollSlide();
        g_text_slides = false;
    }
}

extern "C" int DrawMessageBoxWindowUI(const void* box, int text_shown)
{
    const MessageWindow& window = *static_cast<const MessageWindow*>(box);
    if (window.index < 0 || window.index >= kBoxes) {
        return 0;
    }
    WindowState state;
    state.x = window.framePos.x;
    state.y = window.framePos.y;
    state.width = window.frameSize.w;
    state.height = window.frameSize.h;
    state.box = uint8_t(window.index);
    state.style = uint8_t(window.openStyle >> 4);
    state.framed = uint8_t((window.flags & 0xC000) && (window.flags & MSGWIN_ANIMATED) && window.openPhase >= 2 &&
                           window.openPhase < 5 && window.frameSize.w != 0 && window.frameSize.h != 0);
    state.text = uint8_t(text_shown != 0);
    state.jumps = g_jumps[size_t(window.index)];
    ui_screens::link_mark(window.layer, ui_screens::kMessageBoxes, kWindow, &state, sizeof(state));
    return 1;
}

namespace {

// The arrow of a box that waits for a button while it asks a question, which goes with the hand into one mark
struct Arrow {
    bool shown = false;
    int16_t x = 0, y = 0;
    uint8_t step = 0;  // which of the arrow's 6 images
};
std::array<Arrow, kBoxes> g_arrows{};

void link_cursors(const MessageWindow& window, const Arrow& arrow, int hand_x, int hand_y, uint16_t palette,
                  int light)
{
    CursorState state;
    state.box = uint8_t(window.index);
    state.arrow = uint8_t(arrow.shown);
    state.arrow_step = arrow.step;
    state.arrow_x = arrow.x;
    state.arrow_y = arrow.y;
    state.hand = uint8_t((window.flags & MSGWIN_CHOICE) != 0);
    state.hand_x = int16_t(hand_x);
    state.hand_y = int16_t(hand_y);
    state.counter = g_frameCounter;
    state.palette = palette;
    state.u = uint8_t(light ? 156 : 192);
    state.jumps = g_jumps[size_t(window.index)];
    std::memcpy(state.sway, g_cursorWiggle, sizeof(state.sway));
    ui_screens::link_mark(window.layer, ui_screens::kMessageBoxes, kCursors, &state, sizeof(state));
}

// Where the hand points at choice n of a question, from the window's corner, as DrawMessageBoxCursors puts it
void choice_place(const MessageWindow& window, int n, int& x, int& y)
{
    const bool list = (window.flags & MSGWIN_LIST_MODE) != 0;
    x = window.script[n * 2 + 3] * (list || !g_englishVersion ? 12 : 2) - (list ? 8 : 0);
    y = GetMessageLineY(const_cast<MessageWindow*>(&window), window.script[n * 2 + 4]) + (list ? 7 : 0);
}

}  // namespace

extern "C" int DrawMessageBoxArrowUI(const void* box, int x, int y, int step)
{
    const MessageWindow& window = *static_cast<const MessageWindow*>(box);
    if (window.index < 0 || window.index >= kBoxes) {
        return 0;
    }
    const Arrow arrow{true, int16_t(x), int16_t(y), uint8_t(step)};
    if (window.flags & MSGWIN_CHOICE) {
        g_arrows[size_t(window.index)] = arrow;
    } else {
        link_cursors(window, arrow, 0, 0, 0, 0);
    }
    return 1;
}

extern "C" int DrawMessageBoxHandUI(const void* box, int x, int y, uint16_t palette, int light)
{
    const MessageWindow& window = *static_cast<const MessageWindow*>(box);
    if (window.index < 0 || window.index >= kBoxes) {
        return 0;
    }
    Arrow& arrow = g_arrows[size_t(window.index)];
    link_cursors(window, arrow, x, y, palette, light);
    arrow.shown = false;
    return 1;
}

extern "C" void MessageBoxClicks(const void* box)
{
    const MessageWindow& window = *static_cast<const MessageWindow*>(box);
    if (window.flags & MSGWIN_CHOICE) {
        if (PointerWentBack()) {
            PressNextFrame(CANCEL_BUTTON);
        }
        return;
    }
    if (!(window.flags & MSGWIN_WAIT_BUTTON) && !PlayingAnArea()) {
        return;
    }
    if (PointerOnArea(window.boxPos.x, window.boxPos.y, window.boxPos.x + window.boxSize.w,
                      window.boxPos.y + window.boxSize.h, 1) &
        4) {
        PressNextFrame(CONFIRM_BUTTON);
    }
}

// A choice's row reaches right to the next choice on its line, or to the window's edge
extern "C" int MessageBoxPointedChoice(const void* box, int choice)
{
    const MessageWindow& window = *static_cast<const MessageWindow*>(box);
    const int count = window.script[2] & 15, height = (window.flags & MSGWIN_LIST_MODE) ? 12 : 16;
    for (int n = 0; n < count; ++n) {
        int x, y;
        choice_place(window, n, x, y);
        int right = window.boxPos.x + window.boxSize.w;
        for (int other = 0; other < count; ++other) {
            int other_x, other_y;
            choice_place(window, other, other_x, other_y);
            if (other_y == y && other_x > x) {
                right = std::min(right, window.x + other_x - 2);
            }
        }
        const int top = window.y + y + 6 - height / 2;
        const int found = PointerOnArea(window.x + x - 2, top, right, top + height, 1);
        if (found & 4) {
            PressNextFrame(CONFIRM_BUTTON);
            return n;
        }
        if (found & 2) {
            return n;
        }
    }
    return choice;
}
