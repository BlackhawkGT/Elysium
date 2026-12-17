// The shops' lists (DrawShopMenu), Roll's diary (FlutterEvent74_DrawChoiceList) and the weapon development lists
// (WeaponDevelopmentMenu_DrawItemList)
#include "game_platform/screens/ui_screens.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/game_input.h"
#include "game_platform/game_prefix.h"
#include "game_platform/text/message_text.h"
#include "input/controller.h"
#include "platform/ps1_numbers.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "colors.h"
#include "gameplay_state.h"
#include "items.h"
#include "menus.h"
#include "shop_price_text.h"
#include "game_macros.h"
#include "shop_tables.h"
#include "shop_menu.h"
#include "texture_pages.h"
#include "frame_counter.h"
#include "game_globals.h"
#include "diary_menu_drawing.h"
int FormatMessageInteger(int value, char* out, int noPadding);
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

constexpr int kListPart = 1;
constexpr int kRowHeight = 16;
constexpr int kKeptRows = 12;  // the rows kept around the first one shown

enum Kind : uint8_t { kShop, kDiary, kWeapons };

struct Row {
    int16_t text = -1;  // an item, or a diary title
    uint8_t color = 0;  // palette, 8 when dim
    uint8_t price = 0;
    uint8_t price_text[12] = {};
    uint32_t icon = 0;
};

struct ListState {
    const void* menu = nullptr;
    Kind kind = kShop;
    uint8_t rows = 0, top = 0, cursor_row = 0xFF, dimmed = 0;
    uint8_t up = 0, down = 0;
    int8_t slide = 0;
    uint8_t first = 0;  // the list row kept_rows[0] holds
    int16_t list_top = 0;
    int16_t name_x = 0, area_left = 0, area_width = 0, area_height = 0;
    int16_t hand_x = 0;
    uint8_t dim_hand = 0;
    uint16_t counter = 0;
    int16_t bar_x = 0, bar_y = 0;  // 0 when there is no scroll bar
    uint8_t count = 0, shown = 0;
    int8_t arrow = 0;
    int8_t sway[16] = {};
    Row kept_rows[kKeptRows];
};

ui_screens::FrameStates<ListState> g_list;
uint32_t g_list_frame = 0;
int g_clicked_row = -1;

float rows_scrolled(int top, int slide)
{
    int offset = 0;
    if (slide != 0 && std::abs(slide) < 3) {
        const int step = std::abs(slide) % 3;
        offset = slide > 0 ? (step == 1 ? 10 : 5) : (step == 1 ? 5 : 10) - kRowHeight;
    }
    return float(top * kRowHeight + offset);
}

void arrow(uint32_t a, uint32_t b, uint32_t c, uint32_t green)
{
    auto x = [](uint32_t p) { return float(static_cast<int16_t>(p & 0xFFFF)); };
    auto y = [](uint32_t p) { return float(static_cast<int16_t>(p >> 16)); };
    const float corners[6] = {x(a), y(a), x(b), y(b), x(c), y(c)};
    const uint32_t color = green << 8, colors[3] = {color, color, color};
    game_display::ui::outlined_triangle(corners, colors, 0x008000);
}

// As FlutterEvent74_DrawMenuWindow draws it
void draw_scroll_bar(const ListState& list, float scroll)
{
    namespace ui = game_display::ui;
    const float x = list.bar_x, y = list.bar_y;
    const float span = float((list.shown - 2) * kRowHeight + 8);
    ui::drawing_mode(game_display::kDrawingMode | INTERFACE_TEXTURE_PAGE);
    ui::sprite(x, y, 240, 128, 8, 16, 0x7F53, COLOR_NEUTRAL);
    ui::stretched_sprite(x, y + 16, x + 8, y + 16 + span, 240, 144, 8, 1, 0x7F53, COLOR_NEUTRAL);
    ui::sprite(x, y + 16 + span, 240, 152, 8, 16, 0x7F53, COLOR_NEUTRAL);
    if (list.arrow < 0) {
        ui::sprite(x, y + 8, 248, 128, 8, 8, 0x7F53, COLOR_NEUTRAL);
    } else if (list.arrow > 0) {
        ui::sprite(x, y + 16 + span, 248, 136, 8, 8, 0x7F53, COLOR_NEUTRAL);
    }
    float thumb = 0, thumb_y = y + 16;
    if (list.count > 0 && list.shown < list.count) {
        thumb = float((list.shown * int(span) + list.count - 1) / list.count);
        thumb_y += scroll / kRowHeight * span / float(list.count);
    } else if (list.count > 0) {
        thumb = span;
    }
    ui::stretched_sprite(x, thumb_y, x + 7, thumb_y + thumb, 248, 144, 7, 1, 0x7F53, COLOR_NEUTRAL);
}

const uint8_t* row_text(const ListState& list, const Row& row)
{
    if (list.kind == kDiary) {
        const uint8_t* const titles = g_diaryEntryTitles;
        return titles + read_u16(titles + 2 * row.text);
    }
    return sub_screen_ui::list_item_name(row.text);
}

void draw_list(const uint32_t* words, size_t count)
{
    namespace ui = game_display::ui;
    if (!g_list.take_words(words, count)) {
        return;
    }
    g_list_frame = ui::frame();
    const ListState& now = g_list.now();
    const ListState& before = g_list.before();
    const ListState& then = before.menu == now.menu && before.list_top == now.list_top ? before : now;
    const float t = ui::progress();
    const float scroll = ui_screens::between(rows_scrolled(then.top, then.slide), rows_scrolled(now.top, now.slide), t);
    if (now.bar_x) {
        draw_scroll_bar(now, scroll);
    }
    ui::area(now.area_left, float(now.list_top - 1), now.area_width, now.area_height);
    const float room = float(now.area_left + now.area_width - now.name_x);
    const int first = int(std::floor(scroll / kRowHeight)) - 1;
    for (int n = first; n <= first + now.rows + 1; ++n) {
        const int kept = n - now.first;
        if (kept < 0 || kept >= kKeptRows || now.kept_rows[kept].text < 0) {
            continue;
        }
        const Row& row = now.kept_rows[kept];
        const float y = float(now.list_top + n * kRowHeight) - scroll;
        const uint32_t palette = row.color & 7, shade = row.color & 8 ? 5 : 8;
        message_text::draw_line(now.name_x, y, row_text(now, row), palette, shade, room);
        if (row.price) {
            message_text::draw_line(187, y, row.price_text + 2, palette, shade);
        }
        if (row.icon) {
            sub_screen_ui::list_icon(37, y - 2, row.icon);
        }
    }
    ui::whole_area();
    const float counter = ui_screens::counter_between(now.counter, t);
    if (now.cursor_row != 0xFF) {
        float row = float(now.cursor_row);
        if (then.cursor_row != 0xFF) {
            row = ui_screens::between(float(then.cursor_row), row, t);
        }
        const float x = float(now.hand_x) + (now.dimmed ? 0.0f : ui_screens::hand_sway(now.sway, now.counter, t));
        const uint32_t shade = now.dimmed ? now.dim_hand : 128;
        ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::texture_page(960, 256));
        ui::sprite(x, row * kRowHeight + float(now.list_top), 192, 144, 12, 12, 0x7F3C, shade * 0x010101);
    }
    if (now.kind == kShop) {
        const float phase = std::fmod(counter, 32.0f);
        const uint32_t green =
            uint32_t(std::lround(std::clamp(phase <= 16 ? 127 + phase * 8 : 383 - phase * 8, 0.0f, 255.0f)));
        if (now.up) {
            arrow(g_shopUpArrowPoints[0], g_shopUpArrowPoints[1], g_shopUpArrowPoints[2], green);
        }
        if (now.down) {
            arrow(g_shopDownArrowPoints[0], g_shopDownArrowPoints[1], g_shopDownArrowPoints[2], green);
        }
    }
}

void take_cursor(ListState& state, const void* menu, int visible)
{
    const uint8_t* const bytes = static_cast<const uint8_t*>(menu);
    state.menu = menu;
    state.cursor_row = bytes[4];
    state.top = bytes[5];
    state.rows = static_cast<uint8_t>(std::clamp<int>(bytes[6], 0, visible));
    state.slide = static_cast<int8_t>(bytes[9]);
    state.count = bytes[6];
    state.shown = bytes[7];
    const int moving = static_cast<int8_t>(bytes[8]) + static_cast<int8_t>(bytes[9]);
    state.arrow = static_cast<int8_t>(moving < 0 ? -1 : moving > 0 ? 1 : 0);
    state.counter = g_frameCounter;
    state.first = static_cast<uint8_t>(std::max(static_cast<int8_t>(bytes[5]) - 2, 0));
}

int link(const ListState& state)
{
    ui_screens::link_mark(3, ui_screens::kList, kListPart, &state, sizeof(state));
    return 1;
}

}  // namespace

namespace list_ui {

void draw(int part, const uint32_t* state, size_t words)
{
    if (part == kListPart) {
        draw_list(state, words);
    }
}

std::string describe(int part, const uint32_t* state, size_t words)
{
    static const char* const kNames[] = {"a shop's list", "Roll's diary", "a weapon development list"};
    if (ListState s; part == kListPart && ui_screens::read_state(s, state, words)) {
        char text[120];
        std::snprintf(text, sizeof(text), "%s from row %d, the cursor on row %d, drawn at every frame",
                      kNames[std::min<int>(s.kind, 2)], s.top, s.cursor_row == 0xFF ? -1 : s.cursor_row);
        return text;
    }
    return "a list drawn at every frame from the game's state";
}

}  // namespace list_ui

extern "C" int DrawShopListUI(const void* menu, uint32_t list_mode)
{
    const ShopMenu& shop = *static_cast<const ShopMenu*>(menu);
    ListState state;
    take_cursor(state, menu, 6);
    state.kind = kShop;
    state.dimmed = shop.progress.values.step != 0;
    state.up = shop.topRow > 0;
    state.down = shop.itemCount - shop.topRow > shop.visibleRows;
    state.list_top = 63;
    state.name_x = 52;
    state.area_left = 25;
    state.area_width = 276;
    state.area_height = static_cast<int16_t>(state.rows * kRowHeight - 1);
    state.hand_x = 24;
    state.dim_hand = 96;
    std::memcpy(state.sway, g_shopCursorSway, sizeof(state.sway));
    bool ended = false;
    for (int k = 0; k < kKeptRows; ++k) {
        Row& row = state.kept_rows[k];
        const int n = state.first + k;
        if (ended || n > shop.itemCount) {
            continue;
        }
        const int item = g_shopItemList[n];
        row.text = static_cast<int16_t>(item);
        row.color = state.dimmed ? 8 : 0;
        if (item == ITEM_LIST_END) {
            ended = true;
            continue;
        }
        int price = 0;
        if (list_mode & 2) {
            price = (GetShopPrice(short(item), 0) + 3) >> 2;
        } else {
            price = GetShopPrice(short(item), 1);
            if (price > int(g_gameplayState.zenny)) {
                row.color |= 8;
            }
        }
        std::memcpy(row.price_text, g_shopPriceTexts[0].script, sizeof(row.price_text));
        FormatMessageInteger(price, reinterpret_cast<char*>(row.price_text) + 2, 0);
        row.price = 1;
        row.icon = ui_screens::shop_item_icon(std::max(item - ITEM_FLAG_BASE, 0));
    }
    return link(state);
}

extern "C" int DrawDiaryListUI(const void* menu)
{
    const DiaryMenu& diary = *static_cast<const DiaryMenu*>(menu);
    ListState state;
    take_cursor(state, menu, 6);
    state.kind = kDiary;
    state.dimmed = diary.active != 0;
    state.list_top = 92;
    state.name_x = 97;
    state.area_left = 82;
    state.area_height = static_cast<int16_t>(state.rows * kRowHeight - 1);
    state.hand_x = 81;
    state.dim_hand = 96;
    state.bar_x = 234;
    state.bar_y = 87;
    state.area_width = static_cast<int16_t>(state.bar_x - state.area_left);  // the titles reach up to the scroll bar
    std::memcpy(state.sway, g_diaryCursorBob, sizeof(state.sway));
    for (int k = 0; k < kKeptRows; ++k) {
        const int n = state.first + k;
        if (n >= diary.itemCount) {
            break;
        }
        // Unread rows (the top bit) take palette 2
        const uint8_t diary_item = g_diaryMenuEntries[n];
        state.kept_rows[k].text = diary_item & 0x7F;
        state.kept_rows[k].color = static_cast<uint8_t>(((diary_item >> 6) & 2) | (state.dimmed ? 8 : 0));
    }
    return link(state);
}

extern "C" int DrawWeaponListUI(const void* menu, const short* items, int left, int top, int visible_rows,
                                 const signed char* sway)
{
    const WeaponDevelopmentMenu& list = *static_cast<const WeaponDevelopmentMenu*>(menu);
    ListState state;
    take_cursor(state, menu, visible_rows);
    state.kind = kWeapons;
    state.dimmed = list.progress.menu.pageStep != 0;
    state.list_top = static_cast<int16_t>(top + 4);
    state.name_x = static_cast<int16_t>(left + 27);
    state.area_left = static_cast<int16_t>(left);
    state.area_width = 146;
    state.area_height = static_cast<int16_t>(state.rows * kRowHeight);
    state.hand_x = static_cast<int16_t>(left + 11);
    state.dim_hand = 80;
    state.bar_x = static_cast<int16_t>(left + 154);
    state.bar_y = static_cast<int16_t>(top);
    std::memcpy(state.sway, sway, sizeof(state.sway));
    for (int k = 0; k < kKeptRows; ++k) {
        const int n = state.first + k;
        if (n >= list.counts.bytes.itemCount) {
            break;
        }
        if (items[n] >= 0) {
            state.kept_rows[k].text = items[n];
            state.kept_rows[k].color = state.dimmed ? 8 : 0;
        }
    }
    return link(state);
}

extern "C" int ListPointer(const void* menu, short* cursor, short* scroll)
{
    const game_input::Pointer& pointer = game_input::pointer();
    const uint8_t* const bytes = static_cast<const uint8_t*>(menu);
    const ListState& now = g_list.now();
    if (g_list_frame != game_display::ui::frame() || now.menu != menu || !PointerInUse()) {
        g_clicked_row = -1;
        return 0;
    }
    if (pointer.wheel != 0) {
        *scroll = short(std::clamp(*scroll - pointer.wheel, 0, std::max(bytes[6] - bytes[7], 0)));
    }
    for (int r = 0; r < now.rows; ++r) {
        const int row_top = now.list_top - 1 + r * kRowHeight;
        if (PointerOnArea(now.area_left, row_top, now.area_left + now.area_width, row_top + kRowHeight, 1)) {
            if (pointer.clicked) {
                g_clicked_row = r;
            }
            if (pointer.moved || pointer.clicked) {
                *cursor = short(r);
            }
        }
    }
    if (pointer.back) {
        PressNextFrame(g_englishVersion ? input::kTriangle : input::kCross);
    }
    const bool confirm = g_clicked_row == bytes[4] && *cursor == bytes[4] && *scroll == int8_t(bytes[5]);
    if (confirm) {
        g_clicked_row = -1;
    }
    return confirm ? 1 : 0;
}

extern "C" int ListShown(void)
{
    return g_list_frame == game_display::ui::frame();
}
