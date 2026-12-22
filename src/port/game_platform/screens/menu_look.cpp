#include "game_platform/screens/menu_look.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/game_prefix.h"
#include "game_platform/screens/scroll_bar.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>
extern "C" {
#include "colors.h"
#include "controller.h"
#include "texture_pages.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "main_video.h"
}

extern "C" {
extern menu_look::ScreenArea g_screenModeDrawAreas[];
}

namespace menu_look {

namespace {

uint32_t*& next_packet()
{
    return g_nextPacket;
}

uint32_t texel(int u, int v)
{
    return uint32_t(u | v << 8);
}

}  // namespace

uint32_t* layer(int number)
{
    return &g_currentDrawBuffer->orderingTable[number];
}

uint32_t position(int x, int y)
{
    return uint32_t(uint16_t(x)) | uint32_t(uint16_t(y)) << 16;
}

const ScreenArea& screen_area()
{
    return g_screenModeDrawAreas[g_drawBufferIndex + g_screenMode * 2];
}

void Group::add(std::initializer_list<uint32_t> words)
{
    uint32_t*& free = next_packet();
    uint32_t* const packet = free;
    free += 1 + words.size();
    setlen(packet, words.size());
    std::copy(words.begin(), words.end(), packet + 1);
    if (last_) {
        setaddr(last_, PACKET_LINK(packet));
    } else {
        first_ = packet;
    }
    last_ = packet;
}

void Group::sprite(int x, int y, int u, int v, int width, int height, uint32_t palette)
{
    add({(ps1_gpu::kRectangle | ps1_gpu::kTextured) << 24 | COLOR_NEUTRAL, position(x, y), texel(u, v) | palette << 16,
         uint32_t(width | height << 16)});
}

void Group::box(int x, int y, int width, int height, uint32_t color)
{
    add({ps1_gpu::kRectangle << 24 | color, position(x, y), uint32_t(width | height << 16)});
}

void Group::drawing_area(int x, int y, int width, int height)
{
    add({ps1_gpu::area_corner_word(ps1_gpu::kSetAreaTopLeft, x, y),
         ps1_gpu::area_corner_word(ps1_gpu::kSetAreaBottomRight, x + width - 1, y + height - 1)});
}

void Group::link(int layer)
{
    uint32_t* const table_place = menu_look::layer(layer);
    if (first_) {
        addPrims(table_place, first_, last_);
    }
    first_ = last_ = nullptr;
}

CutOffRows::CutOffRows(int left, int top, int width, int height, int slide)
    : left_(left), top_(top), width_(width), height_(height), slide_(slide)
{
    const ScreenArea& screen = screen_area();
    drawing_area(screen.x + left, screen.y + top, width, height);
    add({game_display::kDrawingMode | SUB_SCREEN_TEXTURE_PAGE});
    add({game_display::kSlideBegin | uint16_t(slide)});
    Group words_end;
    words_end.add({game_display::kSlideEnd});
    words_end.drawing_area(screen.x, screen.y, screen.width, screen.height);
    words_end.link(3);
}

void CutOffRows::link()
{
    const ScreenArea& screen = screen_area();
    Group words_start;
    words_start.drawing_area(screen.x + left_, screen.y + top_, width_, height_);
    words_start.add({game_display::kSlideBegin | uint16_t(slide_)});
    words_start.link(3);
    add({game_display::kSlideEnd});
    drawing_area(screen.x, screen.y, screen.width, screen.height);
    Group::link(4);
}

uint32_t pulsed(uint32_t dark, uint32_t light)
{
    const int phase = g_frameCounter % 48;
    const float glow = float(phase <= 24 ? phase * 4 : (56 - phase) * 4 - 32) / 96.0f;
    uint32_t mixed = 0;
    for (int shift = 0; shift < 24; shift += 8) {
        const float from = float((dark >> shift) & 0xFF), to = float((light >> shift) & 0xFF);
        mixed |= uint32_t(std::lround(from + (to - from) * glow)) << shift;
    }
    return mixed;
}

game_text::Style word_style(uint32_t color)
{
    game_text::Style style;
    style.size = kWordSize;
    style.color = color;
    style.weight = game_text::kBold;
    style.thicker = kThicker;
    return style;
}

float text_width(std::u16string_view text)
{
    return game_text::width(text, word_style(0));
}

void boxed_word(Group& boxes, int x, int y, int width, uint32_t box, std::u16string_view text, uint32_t color,
                bool chosen)
{
    boxes.box(x, y, width, kBoxHeight, chosen ? pulsed(kChosenDark, kChosenLight) : box);
    game_text::Style style = word_style(chosen ? pulsed(kChosenTextDark, kChosenTextLight) : color);
    // A word longer than its box is drawn narrower
    const float room = float(width - 6), wide = game_text::width(text, style);
    if (wide > room && wide > 0) {
        style.squeeze = room / wide;
    }
    const float left = float(x) + (float(width) - game_text::width(text, style)) / 2;
    const float baseline = float(y) + (float(kBoxHeight) + game_text::cap_height(style)) / 2;
    game_text::add_line(layer(3), left, baseline, text, style);
}

void value_arrows(int left, int right, int y, bool chosen, bool lower, bool higher)
{
    const game_text::Style arrows = word_style(chosen ? pulsed(kChosenTextDark, kChosenTextLight) : kLitText);
    const float baseline = float(y) + (float(kBoxHeight) + game_text::cap_height(arrows)) / 2;
    const float inset = (float(kArrowWidth) - game_text::width(u"▶", arrows)) / 2;
    if (lower) {
        game_text::add_line(layer(3), float(left) + inset, baseline, u"◀", arrows);
    }
    if (higher) {
        game_text::add_line(layer(3), float(right - kArrowWidth) + inset, baseline, u"▶", arrows);
    }
}

void row_bar(Group& group, int left, int right, int y)
{
    const uint32_t start = uint32_t(left + 8), end = uint32_t(right), top = uint32_t(y + 6) << 16,
                   bottom = uint32_t(y + 14) << 16;
    group.sprite(left, y + 6, 128, 144, 8, 8, 0x7F12);
    group.add({(ps1_gpu::kPolygon | ps1_gpu::kFourCorners | ps1_gpu::kTextured) << 24 | COLOR_NEUTRAL, start | top,
               texel(136, 144) | 0x7F12 << 16, end | top, texel(144, 144) | SUB_SCREEN_TEXTURE_PAGE << 16,
               start | bottom, texel(136, 152), end | bottom, texel(144, 152)});
    group.sprite(right, y + 6, 144, 144, 8, 8, 0x7F12);
}

void options_title(Group& shapes)
{
    shapes.add({game_display::kDrawingMode | SUB_SCREEN_TEXTURE_PAGE});
    shapes.sprite(112, 16, 144, 16, 96, 16, 0x7F10);
}

void TypedHelp::show(std::u16string help)
{
    if (help != text_) {
        text_ = std::move(help);
        typed_ = 0;
    }
}

void TypedHelp::clear()
{
    text_.clear();
    typed_ = 0;
}

void TypedHelp::draw(int x, int top, int width, int lines, int step)
{
    typed_ = std::min(typed_ + 1, text_.size());
    std::u16string_view help = text_;
    size_t typed = typed_;
    game_text::Style style;
    style.size = kHelpSize;
    style.color = kHelpText;
    const float cap = game_text::cap_height(style);
    for (int k = 0; k < lines && !help.empty() && typed > 0; ++k) {
        std::u16string_view line = help;
        while (game_text::width(line, style) > float(width) && line.rfind(u' ') != std::u16string_view::npos) {
            line = line.substr(0, line.rfind(u' '));
        }
        game_text::add_line(layer(3), float(x), float(top + step * k) + cap + 2.0f,
                            line.substr(0, std::min(typed, line.size())), style);
        const size_t used = std::min(help.size(), line.size() + 1);
        typed = typed > used ? typed - used : 0;
        help.remove_prefix(used);
    }
}

bool inside(float x, float y, int left, int top, int width, int height)
{
    return x >= float(left) && x < float(left + width) && y >= float(top) && y < float(top + height);
}

void MenuList::reset()
{
    row = first = first_shown = 0;
}

void MenuList::choose(int to, int way)
{
    const int first_before = first;
    way = way != 0 ? way : to > row ? 1 : to < row ? -1 : 0;
    row = to;
    first = std::clamp(first, std::max(row - shown + 1, 0), row);
    arrow = way * (first != first_before ? 2 : 1);
}

void MenuList::run()
{
    if (arrow != 0) {
        arrow -= arrow > 0 ? 1 : -1;
    }
}

int MenuList::slide(bool drawn_before)
{
    const int to_go = first * 3 - first_shown;
    const int shown_before = first_shown;
    first_shown += std::abs(to_go) > 3 ? (to_go > 0 ? 3 : -3) : (to_go > 0) - (to_go < 0);
    moved = drawn_before ? first_shown - shown_before : 0;
    return step * moved * 16 / 3;
}

int MenuList::y(int r) const
{
    return top + step * r - step * first_shown / 3;
}

int MenuList::first_in_view() const
{
    return first_shown / 3;
}

int MenuList::end_in_view(int rows) const
{
    return std::min(rows, first_shown / 3 + shown + (first_shown % 3 != 0 ? 1 : 0));
}

void MenuList::draw_scroll_bar(Group& shapes, int rows) const
{
    if (rows <= shown) {
        return;
    }
    ::scroll_bar::draw([&](auto... box) { shapes.box(box...); }, scroll_x, scroll_top, scroll_height, rows, shown,
                       first_shown, arrow, moved, [&](bool begins, int lower) {
                           shapes.add({begins ? game_display::kSlideBegin | uint16_t(lower) : game_display::kSlideEnd});
                       });
}

namespace list_screen {

MenuList list(int top)
{
    return {.top = top, .step = 18, .shown = 6, .scroll_x = 290, .scroll_top = top, .scroll_height = 106};
}

void draw(SubScreenMenu* menu, Group& shapes, const MenuList& list, int rows)
{
    DrawMenuWindow(menu, 16, 31, 288, 140, 2);
    DrawMenuWindow(menu, 16, 171, 288, 46, 0);
    options_title(shapes);
    list.draw_scroll_bar(shapes, rows);
}

void draw_help(TypedHelp& help)
{
    constexpr int kTop = 182, kWidth = 262, kLines = 2, kStep = 16;
    help.draw(kRowLeft, kTop, kWidth, kLines, kStep);
}

}  // namespace list_screen

MenuPad menu_pad(int& sliding, bool number)
{
    const bool english = g_englishVersion != 0;
    const uint32_t confirm = english ? PAD_CROSS : PAD_CIRCLE | PAD_START;
    const uint32_t cancel = english ? PAD_TRIANGLE : PAD_CROSS;
    const uint32_t repeated = g_controller0.repeat;
    int down = (repeated & PAD_DOWN) ? 1 : (repeated & PAD_UP) ? -1 : 0;
    int across = (repeated & PAD_RIGHT) ? 1 : (repeated & PAD_LEFT) ? -1 : 0;
    if (sliding > 0) {
        --sliding;
        down = 0;
        across = number ? across : 0;
    }
    if (down != 0 || (across != 0 && !number)) {
        sliding = 4;
    }
    return {confirm, cancel, g_controller0Pressed, down, across};
}

}  // namespace menu_look
