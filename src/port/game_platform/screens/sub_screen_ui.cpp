// The sub-screen drawn from the game's state at every frame, in place of the game's own drawing, with the
// mouse and the player's own buttons
#include "game_platform/screens/ui_screens.h"

#include "game_platform/screens/control_images.h"
#include "game_platform/game_input.h"
#include "game_platform/game_objects.h"
#include "game_platform/text/game_text.h"
#include "game_platform/screens/menu_look.h"
#include "game_platform/text/message_text.h"
#include "game_platform/screens/scroll_bar.h"
#include "input/controller.h"
#include "platform/ps1_numbers.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <string_view>
#include <vector>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "colors.h"
#include "equipment_page.h"
#include "flag_names.h"
#include "items.h"
#include "map_screen.h"
#include "menus.h"
#include "message_window.h"
#include "sub_screen_tables.h"
#include "frame_counter.h"
#include "game_globals.h"
#include "game_macros.h"
#include "message_flags.h"
#include "items_page.h"
#include "menu_data.h"
#include "menu_drawing.h"
#include "message_data.h"
#include "sub_screen_layout.h"
#include "sub_screen_menu_state.h"
#include "texture_pages.h"
#include "weapon.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

enum Part { kChoices = 1, kItemList, kBar, kStatus, kPartsList, kEquipment, kRatingBars, kListRows, kFloorLabels };


constexpr int kMostChoices = 12;

struct ChoiceState {
    const void* list;
    uint8_t page, count, active;
    int8_t level;
    UIChoice choices[kMostChoices];
};

// The choices drawn in each frame, by their list
struct ChoiceSet {
    const void* list;
    ui_screens::FrameStates<ChoiceState> states;
};
std::vector<ChoiceSet> g_choice_sets;

ui_screens::FrameStates<ChoiceState>& states_of(const void* list)
{
    for (ChoiceSet& set : g_choice_sets) {
        if (set.list == list) {
            return set.states;
        }
    }
    g_choice_sets.push_back({list, {}});
    return g_choice_sets.back().states;
}

struct ItemListState {
    uint8_t list_top, list_count, visible_rows, item_count;
    int8_t scroll_slide, cursor, list_cursor, arrow;
    uint8_t focused, dimmed;
    uint16_t frame_counter;
    int16_t items[std::size(g_menuList)];
};
ui_screens::FrameStates<ItemListState> g_item_list;

struct PartsListState {
    int16_t x, y;  // the list's window
    uint8_t visible_rows, list_top, list_count, kind;
    int8_t scroll_slide, list_cursor, arrow;
    uint8_t cursor_shown, outline, mark_equipped, equipped_count;
    uint8_t equipped[3];
    int16_t selected;  // the part the outline goes around while parts are moved
    uint16_t frame_counter;
    int16_t items[std::size(g_menuList)];
};
ui_screens::FrameStates<PartsListState> g_parts_list;

// The parts in use, with their names and icons at the game's spots for them, or a single one, under a title
struct EquipmentState {
    int16_t x, y;
    uint8_t count, single, cursor_shown;
    int8_t cursor, level, shown_one;
    uint8_t text_colors[4], spot_x[4], spot_y[4], icons[4];
    int16_t items[4];
    uint16_t frame_counter;
};

struct RatingBarsState {
    int16_t x, y;
    uint32_t flags;
    uint8_t count;
    int8_t lengths[STAT_COUNT];
    ui_screens::MaxLabel max_labels[STAT_COUNT];
    int8_t saved[4];  // the Buster's ratings before the change, shown beside them while a part is chosen
};
ui_screens::FrameStates<RatingBarsState> g_rating_bars;

// The rows of a list the game draws itself, where the mouse can pick them
struct ListRows {
    int16_t x, top, width;
    uint8_t rows, focused;
};
ListRows g_list_rows{};
uint32_t g_list_rows_frame = 0;

struct BarState {
    int16_t left;
    uint8_t page, hints, screen, english;
};
ui_screens::FrameStates<BarState> g_bar;

struct StatusState {
    int32_t zenny;
    uint32_t play_time;  // in frames at 60 FPS
    uint8_t special_weapon, english;
};

void box(float x, float y, float width, float height, uint32_t color)
{
    game_display::ui::shaded_rectangle(x, y, x + width, y + height, {color, color, color, color});
}

game_text::Style word_style(uint32_t color)
{
    game_text::Style style;
    style.size = menu_look::kWordSize;
    style.color = color;
    style.weight = game_text::kBold;
    style.thicker = menu_look::kThicker;
    return style;
}

// A control's image fitted into a box in the middle, or its name where there is no image
void control(const control_images::Label& label, float left, float top, float width, float height, uint32_t color,
             float brightness = 1)
{
    // Made darker, as the game's sprites drawn at 0x505050 are
    color = ui_screens::scaled(color, brightness);
    game_text::Style style;
    style.size = 18;
    style.color = label.color ? ui_screens::scaled(label.color, brightness) : color;
    float ink_left = 0, ink_right = 0, above = 0, below = 0;
    if (!label.image || label.text.size() != 1 ||
        !game_text::reach_across(label.text[0], style, ink_left, ink_right)) {
        game_text::Style words = word_style(color);
        const float wide = game_text::width(label.text, words);
        if (wide > width && wide > 0) {
            words.squeeze = width / wide;
        }
        game_display::ui::text(left + (width - game_text::width(label.text, words)) / 2,
                               top + (height + game_text::cap_height(words)) / 2, label.text, words);
        return;
    }
    game_text::reach(label.text, style, above, below);
    const float scale = std::min(width / std::max(ink_right - ink_left, 0.01f), height / std::max(above + below, 0.01f));
    style.size *= scale;
    const float x = left + width / 2 - (ink_left + ink_right) / 2 * scale,
                baseline = top + height / 2 + (above - below) / 2 * scale;
    game_text::Style fill = style;
    fill.color = ui_screens::scaled(control_images::kFillColor, brightness);
    game_display::ui::text(x, baseline, label.fill, fill);
    game_display::ui::text(x, baseline, label.text, style);
}

input::Action confirm_action(bool english)
{
    return english ? input::Action::Cross : input::Action::Circle;
}

input::Action cancel_action(bool english)
{
    return english ? input::Action::Triangle : input::Action::Cross;
}

uint16_t pad_bit(input::Action action)
{
    switch (action) {
    case input::Action::Cross:
        return input::kCross;
    case input::Action::Circle:
        return input::kCircle;
    case input::Action::Triangle:
        return input::kTriangle;
    case input::Action::L2:
        return input::kL2;
    case input::Action::R2:
        return input::kR2;
    default:
        return 0;
    }
}

// Where things can be clicked, as the last frame drew them
struct Area {
    float left = 0, top = 0, right = 0, bottom = 0;
    uint16_t button = 0;
    bool contains(float x, float y) const { return x >= left && x < right && y >= top && y < bottom; }
};
std::vector<Area> g_bar_areas;
uint32_t g_bar_areas_frame = 0;
// The map page's floor labels, which press L1 or R1
std::vector<Area> g_floor_areas;
uint32_t g_floor_areas_frame = 0;

// Where the choices being chosen in the last frame lay
struct ActiveChoices {
    int8_t level = -1;
    int count = 0;
    Area areas[kMostChoices];
    uint32_t frame = 0;
};
ActiveChoices g_active;

// What the mouse pointed at, a choice or a list item (row on the screen and column). A click waits until the
// cursor is there.
int g_pointed_choice = -1;
int g_pointed_row = -1, g_pointed_column = -1;
bool g_confirm = false;
uint16_t g_last_buttons = 0;
int g_scroll = 0;

constexpr int kListLeft = 12, kListTop = 55, kListWidth = 296, kRowsTop = 54, kRowHeight = 16;

// The item list's two columns, and a parts list's rows and width from its corner
constexpr int kItemColumns = 2, kItemColumnLeft = 17, kItemColumnWidth = 136;
constexpr int kPartsRowsLeft = 8, kPartsRowsTop = 4, kPartsRowsWidth = 148;

// The cursor boxes, from a row's corner as the game places them
constexpr int kItemCursorLeft = 22, kItemCursorWidth = 120;
constexpr int kPartsCursorLeft = 23, kPartsCursorTop = 6;
constexpr int kSlotCursorLeft = 15, kSlotCursorTop = 1;
constexpr int kPartsCursorWidth = 122, kCursorHeight = 14;

// The sub-screen's menu screens and the page of the main menu that shows the Status
constexpr int kMainMenuScreen = 1, kOptionsScreen = 6, kStatusPage = 1;

// How far a list has scrolled, in pixels from its first row. The game draws rows 5 and then 10 pixels further
// as it scrolls down, and 6 and then 11 nearer as it scrolls up.
float rows_scrolled(int top, int slide)
{
    int offset = 0;
    if (slide != 0 && std::abs(slide) < 3) {
        const int step = std::abs(slide) % 3;
        if (slide > 0) {
            offset = step == 1 ? 10 : 5;
        } else {
            offset = (step == 1 ? 5 : 10) - kRowHeight;
        }
    }
    return float(top * kRowHeight + offset);
}

float scrolled(const ItemListState& list)
{
    return rows_scrolled(list.list_top, list.scroll_slide);
}

// The red of a cursor's box, brightening and dimming every 64 frames
uint32_t pulse_red(float counter)
{
    const float phase = std::fmod(counter / 2, 32.0f);
    const float red = phase <= 16 ? 127 + phase * 8 : 383 - phase * 8;
    return uint32_t(std::lround(std::clamp(red, 0.0f, 255.0f)));
}

const uint8_t* item_name(int item)
{
    const auto* const names = reinterpret_cast<const uint8_t*>(g_itemNames);
    return names + read_u16(names + 2 * (item >= ITEM_FLAG_BASE ? item - ITEM_FLAG_BASE : item));
}

void draw_choices(const ChoiceState& now, const ChoiceState& before, float progress)
{
    game_display::ui::drawing_mode(game_display::kDrawingMode | now.page);
    for (int i = 0; i < now.count && i < kMostChoices; ++i) {
        const UIChoice& choice = now.choices[i];
        float x = float(choice.x);
        if (i < before.count && before.choices[i].fullX == choice.fullX && before.choices[i].uv == choice.uv) {
            x = ui_screens::between(float(before.choices[i].x), x, progress);
        }
        game_display::ui::sprite(x, float(choice.y), choice.uv & 0xFF, choice.uv >> 8, choice.width, choice.height,
                                 choice.palette, COLOR_NEUTRAL);
    }
    if (now.active) {
        g_active.level = now.level;
        g_active.count = std::min<int>(now.count, kMostChoices);
        for (int i = 0; i < g_active.count; ++i) {
            const UIChoice& choice = now.choices[i];
            g_active.areas[i] = {float(choice.fullX), float(choice.y), float(choice.fullX + choice.width),
                                 float(choice.y + choice.height)};
        }
        g_active.frame = game_display::ui::frame();
    }
}

void draw_item_list(const ItemListState& now, const ItemListState& before, float progress)
{
    const float scroll = ui_screens::between(scrolled(before), scrolled(now), progress);
    const float counter = ui_screens::counter_between(now.frame_counter, progress);
    if (now.focused) {
        box(float(kListLeft + kItemCursorLeft + now.cursor * kItemColumnWidth),
            float(kListTop + now.list_cursor * kRowHeight), kItemCursorWidth, kCursorHeight, pulse_red(counter));
    }
    const int rows = now.visible_rows;
    game_display::ui::area(kListLeft, kListTop, kListWidth, float(rows * kRowHeight - 1));
    const int first = std::max(0, int(std::floor(scroll / kRowHeight)));
    for (int row = first; row <= first + rows; ++row) {
        const float y = float(kRowsTop + row * kRowHeight) - scroll;
        for (int column = 0; column < kItemColumns; ++column) {
            const size_t index = size_t(row) * kItemColumns + size_t(column);
            if (index >= std::size(now.items) || now.items[index] < 0) {
                row = first + rows;
                break;
            }
            const short item = now.items[index];
            const float x = float(kItemColumnLeft + column * kItemColumnWidth);
            if (const uint32_t icon = ui_screens::item_icon(item)) {
                game_display::ui::drawing_mode(game_display::kDrawingMode | INTERFACE_TEXTURE_PAGE);
                game_display::ui::sprite(x, y, int(icon & 0xFF), int((icon >> 8) & 0xFF), 16, 16, icon >> 16,
                                         now.dimmed ? 0x606060 : COLOR_NEUTRAL);
            }
            const uint32_t shade = IsItemUsable(item) && !now.dimmed ? 8 : 5;
            message_text::draw_line(x + 16, y + 1, item_name(item), 0, shade);
        }
    }
    game_display::ui::whole_area();
    const int span = (rows - 2) * kRowHeight + 8;
    scroll_bar::draw_exact(
        [](float x, float y, float width, float height, uint32_t color) { box(x, y, width, height, color); }, 294,
        50, span + 32, now.list_count, rows, scroll / kRowHeight, now.arrow);
}

// The icon the game marks a part in use with, by the kind of parts listed
uint32_t equipped_icon(int kind)
{
    return g_itemIconTextures[kind >= 2 && kind <= 5 ? kind - 1 : 0];
}

void icon_sprite(float x, float y, uint32_t icon)
{
    game_display::ui::drawing_mode(game_display::kDrawingMode | INTERFACE_TEXTURE_PAGE);
    game_display::ui::sprite(x, y, int(icon & 0xFF), int((icon >> 8) & 0xFF), 16, 16, icon >> 16, COLOR_NEUTRAL);
}

// A list of parts, as DrawPartsList draws it
void draw_parts_list(const PartsListState& now, const PartsListState& before, float progress)
{
    const bool same = before.x == now.x && before.y == now.y && before.kind == now.kind;
    const float scroll_now = rows_scrolled(now.list_top, now.scroll_slide);
    const float scroll = same ? ui_screens::between(rows_scrolled(before.list_top, before.scroll_slide), scroll_now,
                                                    progress)
                              : scroll_now;
    const float x = now.x, y = now.y;
    if (now.cursor_shown) {
        box(x + kPartsCursorLeft, float(now.list_cursor * kRowHeight) + y + kPartsCursorTop, kPartsCursorWidth,
            kCursorHeight,
            pulse_red(ui_screens::counter_between(now.frame_counter, progress)));
    }
    const int rows = std::min<int>(now.list_count, now.visible_rows);
    game_display::ui::area(x + kPartsRowsLeft, y + kPartsRowsTop + 1, kPartsRowsWidth, float(rows * kRowHeight - 1));
    const int first = int(std::floor(scroll / kRowHeight));
    for (int n = std::max(first, 0); n <= first + rows && n < int(std::size(now.items)); ++n) {
        const float row_y = y + kPartsRowsTop + float(n * kRowHeight) - scroll;
        const int item = now.items[n];
        const int name = g_equipmentKindFirstItems[now.kind] + item;
        if (name >= 0) {
            message_text::draw_line(x + 24, row_y + 2, item_name(name), 0, 8);
        }
        if (now.mark_equipped && item != 0) {
            for (int k = 0; k < now.equipped_count; ++k) {
                if (item == now.equipped[k]) {
                    icon_sprite(x + 8, row_y, equipped_icon(now.kind));
                }
            }
        }
        if (now.outline && now.selected == n) {
            const float left = x + 23, right = left + 121, top = row_y + 2, bottom = row_y + 15;
            const uint32_t gray = menu_look::rgb(128, 128, 128);
            box(left, top, right - left + 1, 1, gray);
            box(right, top, 1, bottom - top + 1, gray);
            box(left, top, 1, bottom - top + 1, gray);
            box(left, bottom, right - left + 1, 1, gray);
        }
    }
    game_display::ui::whole_area();
    scroll_bar::draw_exact(
        [](float bx, float by, float width, float height, uint32_t color) { box(bx, by, width, height, color); },
        now.x + 160, now.y, (now.visible_rows - 2) * kRowHeight + 8 + 32, now.list_count, now.visible_rows,
        scroll / kRowHeight, now.arrow);
}

// Where the mouse can pick a part in use, as the last frame drew them
void note_part_areas(const EquipmentState& now)
{
    g_active.level = now.level;
    g_active.count = now.count;
    for (int i = 0; i < now.count; ++i) {
        const float left = float(now.spot_x[i] + now.x), top = float(now.spot_y[i] + now.y);
        g_active.areas[i] = {left, top, left + kSlotCursorLeft + kPartsCursorWidth, top + kRowHeight};
    }
    g_active.frame = game_display::ui::frame();
}

// The parts in use (DrawCurrentEquipment), under the window's title, which the game draws
void draw_equipment(const EquipmentState& now, float progress)
{
    const float x = now.x, y = now.y;
    if (now.single) {
        if (now.shown_one >= 0) {
            const int i = now.shown_one;
            icon_sprite(x + 8, y + 4, g_itemIconTextures[now.icons[i]]);
            if (now.items[i] >= 0) {
                message_text::draw_line(x + 24, y + 6, item_name(now.items[i]), 0, now.text_colors[i] & 8 ? 5 : 8);
            }
        }
        return;
    }
    if (now.cursor_shown) {
        const int c = now.cursor;
        box(float(now.spot_x[c] + kSlotCursorLeft) + x, float(now.spot_y[c] + kSlotCursorTop) + y, kPartsCursorWidth,
            kCursorHeight,
            pulse_red(ui_screens::counter_between(now.frame_counter, progress)));
        note_part_areas(now);
    }
    for (int i = 0; i < now.count; ++i) {
        if (!(now.text_colors[i] & 8)) {
            icon_sprite(float(now.spot_x[i]) + x, float(now.spot_y[i]) + y, g_itemIconTextures[now.icons[i]]);
        }
    }
    for (int i = 0; i < now.count; ++i) {
        if (now.items[i] >= 0) {
            message_text::draw_line(float(now.spot_x[i] + 16) + x, float(now.spot_y[i] + 2) + y,
                                    item_name(now.items[i]), 0, now.text_colors[i] & 8 ? 5 : 8);
        }
    }
}

// The rating bars, as DrawRatingBars draws them
void draw_rating_bars(const RatingBarsState& now, const RatingBarsState& before, float progress)
{
    const bool same = before.x == now.x && before.y == now.y && before.flags == now.flags;
    const float x = now.x, y = now.y, bar_x = x + 32;
    const int v = now.flags & RATING_BARS_SAVED_BUSTER ? 80 : 64;
    game_display::ui::drawing_mode(game_display::kDrawingMode | SUB_SCREEN_TEXTURE_PAGE);
    for (int i = 0; i < now.count; ++i) {
        const float length = same ? ui_screens::between(float(before.lengths[i]), float(now.lengths[i]), progress)
                                  : float(now.lengths[i]);
        const float bar_y = y + 8 + float(i * 8);
        ui_screens::draw_rating_bar(bar_x, bar_y, length, 176, v);
        ui_screens::draw_max_label(bar_x, bar_y, now.max_labels[i], 144, 112);
    }
    if (now.flags & RATING_BARS_SAVED_BUSTER) {
        for (int i = 0; i < 4; ++i) {
            ui_screens::draw_rating_bar(bar_x, y + 8 + float(i * 8), now.saved[i], 176, 72);
        }
    }
    if (now.flags & RATING_BARS_SPECIAL_WEAPON) {
        for (const RatingBarLabelSprite& label : g_ratingBarLabelSprites) {
            game_display::ui::sprite(x - 58 + float(label.x), y + 4 + float(label.y), label.uv & 0xFF,
                                     (label.uv >> 8) & 0xFF, label.wh & 0xFFFF, label.wh >> 16, label.uv >> 16,
                                     COLOR_NEUTRAL);
        }
    }
    game_display::ui::sprite(x, y + 8, 144, 64, 32, now.flags & RATING_BARS_SPECIAL_WEAPON ? 40 : 32, 0x7F11,
                             COLOR_NEUTRAL);
}

// The game's image of a bar part, page hint or floor label, with the player's own button in place of the symbol
// between columns `skip` and `skip_end`
void image_with_button(int page, float x, float y, int u, int v, int width, int height, int skip, int skip_end,
                         int top, int bottom, input::Action button)
{
    game_display::ui::drawing_mode(game_display::kDrawingMode | uint32_t(page));
    if (skip > u) {
        game_display::ui::sprite(x, y, u, v, skip - u, height, 0x7F10, COLOR_NEUTRAL);
    }
    if (u + width > skip_end) {
        game_display::ui::sprite(x + float(skip_end - u), y, skip_end, v, u + width - skip_end, height, 0x7F10,
                                 COLOR_NEUTRAL);
    }
    control(control_images::pad_button(button), x + float(skip - u), y + float(top), float(skip_end - skip),
            float(bottom - top), menu_look::kBoxText);
}

void image_with_button(int page, float x, float y, int u, int width, int skip, int skip_end, int top, int bottom,
                         input::Action button)
{
    image_with_button(page, x, y, u, 0, width, 16, skip, skip_end, top, bottom, button);
}

// The floor labels as DrawMapScrollArrows drew them, "R1 UP" at (268, 36) and "L1 DOWN" at (88, 36), from
// texture page 7. The button's box is their first 13 columns.
struct FloorLabelsState {
    uint8_t up = 0, down = 0;
};

void draw_floor_labels(const FloorLabelsState& state)
{
    g_floor_areas.clear();
    g_floor_areas_frame = game_display::ui::frame();
    if (state.up) {
        image_with_button(7, 268, 36, 48, 72, 32, 8, 48, 61, 0, 8, input::Action::R1);
        g_floor_areas.push_back({268, 36, 297, 44, input::kR1});
    }
    if (state.down) {
        image_with_button(7, 88, 36, 48, 64, 40, 8, 48, 61, 0, 8, input::Action::L1);
        g_floor_areas.push_back({88, 36, 128, 44, input::kL1});
    }
}

// Columns of the confirm and cancel symbols (9 pixels square) in the bottom bar's image, US and Japanese
struct BarSymbols {
    int confirm, cancel, end;
};
constexpr BarSymbols kBarEnglish{28, 76, 125}, kBarJapanese{23, 58, 128};

void draw_bar(const BarState& now)
{
    const bool english = now.english != 0;
    const BarSymbols& symbols = english ? kBarEnglish : kBarJapanese;
    g_bar_areas.clear();
    g_bar_areas_frame = game_display::ui::frame();
    // The bar's image from its 17th column on, on texture page 13 in the main menu and 7 on the other pages
    const int first = 16;
    const float x = float(now.left), y = 208;
    game_display::ui::drawing_mode(game_display::kDrawingMode | now.page);
    game_display::ui::sprite(x + float(first), y, first, 0, symbols.confirm - first, 16, 0x7F10, COLOR_NEUTRAL);
    image_with_button(now.page, x + float(symbols.confirm), y, symbols.confirm, symbols.cancel - symbols.confirm,
                        symbols.confirm, symbols.confirm + 9, 6, 15, confirm_action(english));
    image_with_button(now.page, x + float(symbols.cancel), y, symbols.cancel, 128 - symbols.cancel, symbols.cancel,
                        symbols.cancel + 9, 6, 15, cancel_action(english));
    g_bar_areas.push_back({x + float(symbols.confirm - 2), y, x + float(symbols.cancel - 2), y + 16,
                           pad_bit(confirm_action(english))});
    g_bar_areas.push_back({x + float(symbols.cancel - 2), y, x + float(symbols.end + 1), y + 16,
                           pad_bit(cancel_action(english))});
    if (now.hints) {
        image_with_button(7, 16, 18, 128, 64, 128, 147, 1, 11, input::Action::L2);
        image_with_button(7, 240, 18, 192, 64, 237, 256, 1, 11, input::Action::R2);
        g_bar_areas.push_back({16, 18, 80, 30, input::kL2});
        g_bar_areas.push_back({240, 18, 304, 30, input::kR2});
    }
}

// The main menu's status, with the grid's own marks (zenny mark, colons, h, m and s) covered with its plain tile
// and drawn again in the font
constexpr float kDigitHeight = 12;  // the game's digits fill rows 4 to 15 of their 8 x 16 cells

std::vector<Area> g_status_areas;
uint32_t g_status_areas_frame = 0;

game_text::Style status_style(float height, char16_t measured)
{
    game_text::Style style;
    style.size = 10;
    style.color = 0xFFFFFF;
    float above = 0, below = 0;
    if (game_text::reach_up_and_down(measured, style, above, below) && above + below > 0) {
        style.size *= height / (above + below);
    }
    return style;
}

void centered(char16_t character, float left, float width, float baseline, const game_text::Style& style)
{
    float ink_left = 0, ink_right = 0;
    if (!game_text::reach_across(character, style, ink_left, ink_right)) {
        ink_right = game_text::width(std::u16string_view(&character, 1), style);
    }
    game_display::ui::text(left + width / 2 - (ink_left + ink_right) / 2, baseline, std::u16string_view(&character, 1),
                           style);
}

// A letter as large as a box lets it, in its middle
void fitted(char16_t letter, float left, float top, float width, float height)
{
    game_text::Style style;
    style.size = 10;
    style.weight = game_text::kBold;
    style.color = 0xFFFFFF;
    float ink_left = 0, ink_right = 0, above = 0, below = 0;
    if (!game_text::reach_across(letter, style, ink_left, ink_right) ||
        !game_text::reach_up_and_down(letter, style, above, below)) {
        return;
    }
    const float scale = std::min(width / std::max(ink_right - ink_left, 0.01f), height / std::max(above + below, 0.01f));
    style.size *= scale;
    game_display::ui::text(left + width / 2 - (ink_left + ink_right) / 2 * scale,
                           top + height / 2 + (above - below) / 2 * scale, std::u16string_view(&letter, 1), style);
}

void draw_status(const StatusState& now)
{
    // The grid's plain tile, the one left of the zenny mark
    const uint32_t plain = g_menuLayout.tbl[g_menuLayout.map[10][23]];
    game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | g_menuLayout.tp);
    auto cover = [plain](int x, int y, int width, int height, uint32_t shade = COLOR_NEUTRAL) {
        for (int dy = 0; dy < height; dy += 8) {
            for (int dx = 0; dx < width; dx += 8) {
                game_display::ui::sprite(float(x + dx), float(y + dy), int(plain & 0xFF), int((plain >> 8) & 0xFF),
                                         std::min(8, width - dx), std::min(8, height - dy), plain >> 16, shade);
            }
        }
    };
    cover(195, 82, 8, 12);  // Z
    cover(143, 107, 1, 10);
    cover(176, 107, 1, 10);
    cover(123, 122, 8, 5);  // h
    cover(156, 122, 8, 5);  // m
    cover(187, 122, 8, 5);  // s

    // The zenny a pixel above the middle of its rows (78 to 97), the play time in the middle of its own (102 to 118)
    constexpr float kZennyBaseline = 93, kClockBaseline = 116.5f;
    const game_text::Style digits = status_style(kDigitHeight, u'0');
    // Leading zeros too, as the game draws them
    int zenny = std::clamp(now.zenny, 0, 9999999), divisor = 1000000;
    for (int i = 0; i < 7; ++i, divisor /= 10) {
        centered(char16_t(u'0' + zenny / divisor), float(120 + 10 * i), 8, kZennyBaseline, digits);
        zenny %= divisor;
    }
    const game_text::Style mark = status_style(kDigitHeight, u'Z');
    centered(u'Z', 195, 8, kZennyBaseline, mark);
    const float bar = mark.size * 0.045f, bar_y = kZennyBaseline - kDigitHeight / 2;
    game_display::ui::shaded_rectangle(196, bar_y - bar, 202, bar_y + bar, {0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF});
    // The play time, the hours without a leading 0
    const uint32_t hours = now.play_time / 216000, minutes = now.play_time % 216000 / 3600,
                   seconds = now.play_time % 3600 / 60;
    const uint32_t clock[6] = {hours / 10 % 10, hours % 10, minutes / 10, minutes % 10, seconds / 10, seconds % 10};
    constexpr int kClockX[6] = {118, 130, 150, 162, 182, 194};  // where DrawSubScreenMenu (US 0x8004F890) puts them
    for (int i = 0; i < 6; ++i) {
        if (i != 0 || clock[0] != 0) {
            centered(char16_t(u'0' + clock[i]), float(kClockX[i]), 8, kClockBaseline, digits);
        }
    }
    centered(u':', 143, 1, kClockBaseline - 1, digits);
    centered(u':', 176, 1, kClockBaseline - 1, digits);
    fitted(u'h', 123, 122, 8, 5);
    fitted(u'm', 156, 122, 8, 5);
    fitted(u's', 187, 122, 8, 5);

    // While "Spec.Weapon <-> Lifter" is off the game draws the line again dimmed over the grid's, its words drawn in
    // the font and its arrow the game's
    const float brightness = now.special_weapon ? 1.0f : 0.625f;
    const uint32_t shade = now.special_weapon ? COLOR_NEUTRAL : 0x505050;
    if (!now.special_weapon) {
        game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | g_menuLayout.tp);
        game_display::ui::sprite(120, 152, 216, 96, 40, 16, 0x7F12, shade);
        game_display::ui::sprite(160, 152, 208, 112, 48, 16, 0x7F12, shade);
        game_display::ui::sprite(208, 152, 112, 96, 6, 16, 0x7F12, shade);
    }
    // Both words narrowed alike so the longer one ends where the game's does, and bold, since the regular weight is
    // far thinner
    struct Word {
        int left, right;  // where the game's word lies, both ends included
        std::u16string_view text;
    };
    const Word english_words[] = {{125, 168, u"Spec.Weapon"}, {187, 208, u"Lifter"}};
    const Word japanese_words[] = {{122, 161, u"特殊武器"}, {177, 211, u"持ち上げ"}};
    const auto& words = now.english ? english_words : japanese_words;
    game_text::Style style;
    style.color = ui_screens::scaled(menu_look::kBoxText, brightness);
    style.weight = game_text::kBold;
    style.size = 10;
    float above = 0, below = 0;
    game_text::reach(words[0].text, style, above, below);
    // US capitals fill rows 156 to 164 and Japanese kanji 156 to 165
    style.size *= now.english ? 9 / game_text::cap_height(style) : 10 / std::max(above + below, 0.01f);
    // How far each word's ink reaches from its pen, before narrowing
    struct Reach {
        float left = 0, right = 0;
    };
    Reach reaches[std::size(english_words)];
    float squeeze = 1;
    for (size_t i = 0; i < std::size(reaches); ++i) {
        const std::u16string_view text = words[i].text;
        float first_right = 0, last_left = 0;
        game_text::reach_across(text.front(), style, reaches[i].left, first_right);
        game_text::reach_across(text.back(), style, last_left, reaches[i].right);
        reaches[i].right += game_text::width(text, style) - game_text::width(text.substr(text.size() - 1), style);
        const float ink = reaches[i].right - reaches[i].left;
        if (ink > 0) {
            squeeze = std::min(squeeze, float(words[i].right - words[i].left + 1) / ink);
        }
    }
    style.squeeze = squeeze;
    for (size_t i = 0; i < std::size(reaches); ++i) {
        const Word& word = words[i];
        cover(word.left - 1, 155, word.right - word.left + 3, 12, shade);
        game_text::reach(word.text, style, above, below);
        const float baseline = now.english ? 165 : 161 + (above - below) / 2;
        game_display::ui::text(float(word.left) - reaches[i].left * squeeze, baseline, word.text, style);
    }

    // The switch's button is Circle in the US version and Triangle in the Japanese one
    const input::Action toggle = now.english ? input::Action::Circle : input::Action::Triangle;
    control(control_images::pad_button(toggle), 105, 154, 13, 13, menu_look::kBoxText, brightness);
    g_status_areas.clear();
    g_status_areas.push_back({104, 152, 216, 168, pad_bit(toggle)});
    g_status_areas_frame = game_display::ui::frame();
}

void forget_pointed()
{
    g_pointed_choice = g_pointed_row = g_pointed_column = -1;
    g_confirm = false;
}

// What the sub-screen shows this frame that the mouse can use
struct ShownParts {
    bool bar, status, choices, list, parts, rows, floors;
    bool any() const { return bar || status || choices || list || parts || rows || floors; }
};

// While a message box asks a question the page waits, and the mouse answers the question
bool question_asked()
{
    for (const MessageWindow& box : g_messageBoxes) {
        if ((box.flags & MSGWIN_CHOICE) != 0) {
            return true;
        }
    }
    return false;
}

ShownParts shown_parts(bool asking)
{
    const uint32_t last_frame = game_display::ui::frame();
    ShownParts shown;
    shown.bar = g_bar_areas_frame == last_frame;
    shown.status = !asking && g_status_areas_frame == last_frame &&
                   g_subScreen.navigation.menu.screen == kMainMenuScreen &&
                   g_subScreen.navigation.menu.page == kStatusPage;
    shown.choices = !asking && g_active.frame == last_frame && g_active.count > 0;
    shown.list = !asking && g_item_list.shown() && g_item_list.now().focused;
    shown.parts = !asking && g_parts_list.shown() && g_parts_list.now().cursor_shown;
    shown.rows = !asking && g_list_rows_frame == last_frame && g_list_rows.focused;
    shown.floors = !asking && g_floor_areas_frame == last_frame;
    return shown;
}

// Clicking one of the areas presses its button
void press_area_button(const std::vector<Area>& areas, const game_input::Pointer& pointer, uint16_t& pressed)
{
    for (const Area& area : areas) {
        if (pointer.over && area.contains(pointer.x, pointer.y)) {
            game_input::want_hand();
            if (pointer.clicked) {
                forget_pointed();
                pressed = area.button;
            }
        }
    }
}

bool over_row(const game_input::Pointer& pointer, float x, float y, float width)
{
    return pointer.over && pointer.x >= x && pointer.x < x + width && pointer.y >= y && pointer.y < y + kRowHeight;
}

// A click picks the row and confirms it, and moving the mouse only picks it while no click is waiting
void point_at_row(const game_input::Pointer& pointer, int row, int column)
{
    game_input::want_hand();
    if (pointer.clicked) {
        g_pointed_row = row;
        g_pointed_column = column;
        g_confirm = true;
    } else if (pointer.moved && !g_confirm) {
        g_pointed_row = row;
        g_pointed_column = column;
    }
}

void click_choice(const game_input::Pointer& pointer, bool english, uint16_t& pressed)
{
    int under = -1;
    for (int i = 0; i < g_active.count; ++i) {
        if (pointer.over && g_active.areas[i].contains(pointer.x, pointer.y)) {
            under = i;
        }
    }
    if (under >= 0) {
        game_input::want_hand();
        if (pointer.clicked) {
            g_pointed_choice = under;
            g_confirm = true;
        } else if (pointer.moved && !g_confirm) {
            g_pointed_choice = under;
        }
    }
    if (g_confirm && g_pointed_choice >= 0 && g_pointed_choice == g_subScreen.cursor) {
        forget_pointed();
        pressed = pad_bit(confirm_action(english));
    }
}

void click_item(const game_input::Pointer& pointer, bool english, uint16_t& pressed)
{
    const ItemListState& list = g_item_list.now();
    int row = -1, column = -1;
    for (int r = 0; r < list.visible_rows; ++r) {
        for (int c = 0; c < kItemColumns; ++c) {
            const size_t index = size_t(list.list_top + r) * kItemColumns + size_t(c);
            const float x = float(kItemColumnLeft + c * kItemColumnWidth), y = float(kRowsTop + r * kRowHeight);
            if (index < list.item_count && list.items[index] >= 0 && over_row(pointer, x, y, float(kItemColumnWidth))) {
                row = r;
                column = c;
            }
        }
    }
    if (row >= 0) {
        point_at_row(pointer, row, column);
    }
    g_scroll = -pointer.wheel;
    if (g_confirm && g_pointed_row == g_subScreen.listCursor && g_pointed_column == g_subScreen.cursor &&
        g_subScreen.listScrollSlide == 0 && g_subScreen.listCursorSlide == 0) {
        forget_pointed();
        pressed = pad_bit(confirm_action(english));
    }
}

// A part of a list, or a row of a list the game draws itself
void click_row(const game_input::Pointer& pointer, bool parts_shown, bool english, uint16_t& pressed)
{
    float x = 0, top = 0, width = 0;
    int rows = 0;
    if (parts_shown) {
        const PartsListState& list = g_parts_list.now();
        x = float(list.x + kPartsRowsLeft);
        top = float(list.y + kPartsRowsTop);
        width = kPartsRowsWidth;
        rows = std::min<int>(list.list_count, list.visible_rows);
    } else {
        x = g_list_rows.x;
        top = g_list_rows.top;
        width = g_list_rows.width;
        rows = g_list_rows.rows;
    }
    int row = -1;
    for (int r = 0; r < rows; ++r) {
        if (over_row(pointer, x, top + float(r * kRowHeight), width)) {
            row = r;
        }
    }
    if (row >= 0) {
        point_at_row(pointer, row, 0);
    }
    g_scroll = -pointer.wheel;
    if (g_confirm && g_pointed_row == g_subScreen.listCursor && g_subScreen.listScrollSlide == 0 &&
        g_subScreen.listCursorSlide == 0) {
        forget_pointed();
        pressed = pad_bit(confirm_action(english));
    }
}

}  // namespace

namespace sub_screen_ui {

void draw(int part, const uint32_t* state, size_t words)
{
    const float progress = game_display::ui::progress();
    switch (part) {
    case kChoices: {
        ChoiceState taken;
        if (!ui_screens::read_state(taken, state, words)) {
            return;
        }
        auto& states = states_of(taken.list);
        states.take(taken);
        draw_choices(states.now(), states.before(), progress);
        break;
    }
    case kItemList: {
        ItemListState taken;
        if (!ui_screens::read_state(taken, state, words)) {
            return;
        }
        g_item_list.take(taken);
        draw_item_list(g_item_list.now(), g_item_list.before(), progress);
        break;
    }
    case kStatus: {
        StatusState taken;
        if (!ui_screens::read_state(taken, state, words)) {
            return;
        }
        draw_status(taken);
        break;
    }
    case kPartsList: {
        PartsListState taken;
        if (!ui_screens::read_state(taken, state, words)) {
            return;
        }
        g_parts_list.take(taken);
        draw_parts_list(g_parts_list.now(), g_parts_list.before(), progress);
        break;
    }
    case kEquipment: {
        EquipmentState taken;
        if (!ui_screens::read_state(taken, state, words)) {
            return;
        }
        draw_equipment(taken, progress);
        break;
    }
    case kListRows:
        if (ui_screens::read_state(g_list_rows, state, words)) {
            g_list_rows_frame = game_display::ui::frame();
        }
        break;
    case kFloorLabels:
        if (FloorLabelsState taken; ui_screens::read_state(taken, state, words)) {
            draw_floor_labels(taken);
        }
        break;
    case kRatingBars: {
        RatingBarsState taken;
        if (!ui_screens::read_state(taken, state, words)) {
            return;
        }
        g_rating_bars.take(taken);
        draw_rating_bars(g_rating_bars.now(), g_rating_bars.before(), progress);
        break;
    }
    case kBar: {
        BarState taken;
        if (!ui_screens::read_state(taken, state, words)) {
            return;
        }
        g_bar.take(taken);
        draw_bar(g_bar.now());
        break;
    }
    }
}

std::string describe(int part, const uint32_t* state, size_t words)
{
    char text[200];
    switch (part) {
    case kChoices:
        if (ChoiceState s; ui_screens::read_state(s, state, words)) {
            std::snprintf(text, sizeof(text),
                          "a menu's %u choices in the sub-screen, drawn at every frame from the game's state: "
                          "texture page %u, depth %d%s",
                          s.count, s.page, s.level, s.active ? ", being chosen" : "");
            return text;
        }
        break;
    case kItemList:
        if (ItemListState s; ui_screens::read_state(s, state, words)) {
            std::snprintf(text, sizeof(text),
                          "the item page's list, drawn at every frame from the game's state: %u items, from row %u "
                          "(sliding %d), the cursor on row %d, column %d%s",
                          s.item_count, s.list_top, s.scroll_slide, s.list_cursor, s.cursor,
                          s.focused ? "" : ", not shown");
            return text;
        }
        break;
    case kBar:
        return "the sub-screen's bar with the buttons that confirm and cancel, and the page hints, drawn at every "
               "frame";
    case kPartsList:
        if (PartsListState s; ui_screens::read_state(s, state, words)) {
            std::snprintf(text, sizeof(text),
                          "a list of parts (kind %u), drawn at every frame from the game's state: %u parts, from "
                          "row %u (sliding %d), the cursor on row %d%s",
                          s.kind, s.list_count, s.list_top, s.scroll_slide, s.list_cursor,
                          s.cursor_shown ? "" : ", not shown");
            return text;
        }
        break;
    case kEquipment:
        return "the parts in use on the equipment page, drawn at every frame from the game's state";
    case kRatingBars:
        return "the rating bars, drawn at every frame from the game's state as they grow";
    case kListRows:
        return "where the mouse can pick the rows of a list the game draws itself";
    case kFloorLabels:
        return "the map's floor labels with the player's own buttons, drawn at every frame";
    case kStatus:
        if (StatusState s; ui_screens::read_state(s, state, words)) {
            std::snprintf(text, sizeof(text),
                          "the main menu's zenny (%d) and play time (%u game frames), drawn at every frame in sharp "
                          "letters",
                          s.zenny, s.play_time);
            return text;
        }
        break;
    }
    return "a part of the sub-screen, drawn at every frame from the game's state";
}

uint16_t buttons()
{
    const game_input::Pointer& pointer = game_input::pointer();
    const bool asking = question_asked();
    const ShownParts shown = shown_parts(asking);
    g_scroll = 0;
    if (!shown.any()) {
        forget_pointed();
        g_last_buttons = 0;
        return 0;
    }
    const bool english = g_englishVersion != 0;
    uint16_t pressed = 0;
    // The options page goes back on a right click itself
    if (pointer.back && g_subScreen.navigation.menu.screen != kOptionsScreen && !asking) {
        forget_pointed();
        pressed = pad_bit(cancel_action(english));
    }
    // The bar and the page hints act at once
    if (shown.bar) {
        press_area_button(g_bar_areas, pointer, pressed);
    }
    // The map's floor labels
    if (shown.floors) {
        press_area_button(g_floor_areas, pointer, pressed);
    }
    // The button that switches the special weapon on
    if (shown.status) {
        press_area_button(g_status_areas, pointer, pressed);
    }
    if (shown.choices) {
        click_choice(pointer, english, pressed);
    }
    if (shown.list) {
        click_item(pointer, english, pressed);
    }
    if (shown.parts || shown.rows) {
        click_row(pointer, shown.parts, english, pressed);
    }
    // A button given in the last frame is still held in the game's eyes
    if (pressed == g_last_buttons) {
        pressed = 0;
    }
    g_last_buttons = pressed;
    return pressed;
}

const uint8_t* list_item_name(int item)
{
    return item_name(item);
}

void list_icon(float x, float y, uint32_t icon)
{
    icon_sprite(x, y, icon);
}

}  // namespace sub_screen_ui

extern "C" int DrawChoicesUI(const void* list, int page, const UIChoice* choices, int count, int level, int active)
{
    ChoiceState state{};
    state.list = list;
    state.page = uint8_t(page);
    state.count = uint8_t(std::clamp(count, 0, kMostChoices));
    state.level = int8_t(level);
    state.active = uint8_t(active != 0);
    std::memcpy(state.choices, choices, sizeof(UIChoice) * state.count);
    ui_screens::link_mark(4, ui_screens::kSubScreen, kChoices, &state, sizeof(state));
    return 1;
}

extern "C" int DrawSubScreenTabsUI(const void* menu)
{
    const auto* sub = static_cast<const SubScreenMenu*>(menu);
    UIChoice tabs[std::size(g_subScreenTabs)];
    for (size_t i = 0; i < std::size(tabs); ++i) {
        const TabSprite& tab = g_subScreenTabs[i];
        tabs[i].x = tabs[i].fullX = int16_t(tab.xy);
        tabs[i].y = int16_t(tab.xy >> 16);
        tabs[i].uv = uint16_t(tab.uv);
        tabs[i].palette = sub->cursor == int(i) ? 0x7F13 : 0x7F12;
        tabs[i].width = uint16_t(tab.wh);
        tabs[i].height = uint16_t(tab.wh >> 16);
    }
    const int page = sub->navigation.menu.page;
    return DrawChoicesUI(g_subScreenTabs, 13, tabs, int(std::size(tabs)), 0, page == 1 || page == 0x32);
}

// The special weapon's button takes the grid's cells 13 and 14 of rows 19 and 20
extern "C" int SubScreenGridTile(int column, int row, int tile)
{
    return (column == 13 || column == 14) && (row == 19 || row == 20) ? 0 : tile;
}

extern "C" int DrawItemListUI(const void* menu, uint32_t flags)
{
    const auto* sub = static_cast<const SubScreenMenu*>(menu);
    ItemListState state{};
    state.list_top = sub->listTop;
    state.list_count = sub->listCount;
    state.visible_rows = sub->visibleRows;
    state.item_count = sub->itemCount;
    state.scroll_slide = sub->listScrollSlide;
    state.cursor = sub->cursor;
    state.list_cursor = int8_t(sub->listCursor);
    const int slide = sub->listCursorSlide + sub->listScrollSlide;
    state.arrow = int8_t(slide < 0 ? -1 : slide > 0 ? 1 : 0);
    state.focused = uint8_t((flags & 1) && sub->listFocused && sub->listCount > 0);
    state.dimmed = uint8_t((flags & 2) != 0);
    state.frame_counter = g_frameCounter;
    std::memcpy(state.items, g_menuList, sizeof(state.items));
    ui_screens::link_mark(3, ui_screens::kSubScreen, kItemList, &state, sizeof(state));
    return 1;
}

extern "C" int DrawPartsListUI(const void* menu, int x, int y, int visible_rows, int kind, uint32_t flags,
                               const uint8_t* equipped, int equipped_count)
{
    const auto* sub = static_cast<const SubScreenMenu*>(menu);
    PartsListState state{};
    state.x = int16_t(x);
    state.y = int16_t(y);
    state.visible_rows = uint8_t(visible_rows);
    state.list_top = sub->listTop;
    state.list_count = sub->listCount;
    state.kind = uint8_t(std::clamp(kind, 0, 5));
    state.scroll_slide = sub->listScrollSlide;
    state.list_cursor = int8_t(sub->listCursor);
    const int slide = sub->listCursorSlide + sub->listScrollSlide;
    state.arrow = int8_t(slide < 0 ? -1 : slide > 0 ? 1 : 0);
    state.cursor_shown = uint8_t((flags & 0x10000) && sub->listFocused && sub->listCount > 0);
    state.outline = uint8_t((flags & 0x100000) != 0);
    state.mark_equipped = uint8_t((flags & 0x80000) == 0);
    state.equipped_count = uint8_t(std::clamp(equipped_count, 0, 3));
    std::memcpy(state.equipped, equipped, state.equipped_count);
    state.selected = sub->selectedItem;
    state.frame_counter = g_frameCounter;
    std::memcpy(state.items, g_menuList, sizeof(state.items));
    ui_screens::link_mark(3, ui_screens::kSubScreen, kPartsList, &state, sizeof(state));
    return 1;
}

// One of the game's spots for the parts in use, with where it lies from the window's corner and which icon it shows
struct IconSpot {
    uint8_t x, y;
    int16_t icon;
};

extern "C" int DrawCurrentEquipmentUI(const void* menu, int x, int y, uint32_t flags, int count, const short* items,
                                      const uint8_t* text_colors, const void* spots)
{
    const auto* sub = static_cast<const SubScreenMenu*>(menu);
    const auto* spot = static_cast<const IconSpot*>(spots);
    EquipmentState state{};
    state.x = int16_t(x);
    state.y = int16_t(y);
    state.count = uint8_t(std::clamp(count, 0, 4));
    state.single = uint8_t((flags & 0x700) != 0x700);
    state.cursor = int8_t(std::clamp(int(int8_t(sub->cursor)), 0, std::max(0, state.count - 1)));
    state.cursor_shown = uint8_t(!state.single && (flags & 0x10000) && state.count > 0);
    // The menu depth whose cursor moves over the parts in use, which is the first one not chosen yet
    const auto* path = static_cast<const int8_t*>(menu);
    int level = 0;
    while (level < 8 && path[level] > 2) {
        ++level;
    }
    state.level = int8_t(level);
    state.shown_one = -1;
    for (int i = 0; i < state.count; ++i) {
        state.items[i] = items[i];
        state.text_colors[i] = text_colors[i];
        state.spot_x[i] = spot[i].x;
        state.spot_y[i] = spot[i].y;
        state.icons[i] = uint8_t(std::clamp<int>(spot[i].icon, 0, int(std::size(g_itemIconTextures)) - 1));
        if (state.shown_one < 0 && ((flags >> i) & 0x100)) {
            state.shown_one = int8_t(i);
        }
    }
    state.frame_counter = g_frameCounter;
    ui_screens::link_mark(4, ui_screens::kSubScreen, kEquipment, &state, sizeof(state));
    return 1;
}

extern "C" int DrawRatingBarsUI(const void* menu, int x, int y, int count, uint32_t flags, const char* levels,
                                const char* max_levels, int infinite)
{
    const auto* sub = static_cast<const SubScreenMenu*>(menu);
    RatingBarsState state{};
    state.x = int16_t(x);
    state.y = int16_t(y);
    state.flags = flags;
    state.count = uint8_t(std::clamp(count, 0, STAT_COUNT));
    for (int i = 0; i < state.count; ++i) {
        state.lengths[i] = int8_t(ui_screens::grown_length(sub->barLengths[i], sub->oldBarLengths[i], sub->barGrowth));
        if (!(flags & RATING_BARS_SAVED_BUSTER)) {
            state.max_labels[i] = ui_screens::max_label(i, levels[i], max_levels[i], infinite != 0);
        }
    }
    if (flags & RATING_BARS_SAVED_BUSTER) {
        for (int i = 0; i < 4; ++i) {
            state.saved[i] = int8_t(ui_screens::bar_length(sub->savedBusterStats[i], max_levels[i]));
        }
    }
    ui_screens::link_mark(4, ui_screens::kSubScreen, kRatingBars, &state, sizeof(state));
    return 1;
}

extern "C" void DrawListRowsUI(int x, int top, int width, int rows, int focused)
{
    const ListRows state{int16_t(x), int16_t(top), int16_t(width), uint8_t(std::clamp(rows, 0, 255)),
                         uint8_t(focused != 0)};
    ui_screens::link_mark(3, ui_screens::kSubScreen, kListRows, &state, sizeof(state));
}

extern "C" int DrawMapFloorLabelsUI(int up, int down)
{
    const FloorLabelsState state{uint8_t(up != 0), uint8_t(down != 0)};
    ui_screens::link_mark(2, ui_screens::kSubScreen, kFloorLabels, &state, sizeof(state));
    return 1;
}

extern "C" int DrawSubScreenBarUI(int left, int page, int hints, int screen)
{
    const BarState state{int16_t(left), uint8_t(page), uint8_t(hints != 0), uint8_t(screen),
                         uint8_t(g_englishVersion != 0)};
    ui_screens::link_mark(4, ui_screens::kSubScreen, kBar, &state, sizeof(state));
    return 1;
}

extern "C" int DrawSubScreenStatusUI(void)
{
    StatusState state{};
    state.zenny = int32_t(g_gameplayState.zenny);
    state.play_time = uint32_t(g_gameplayState.playTime);
    state.special_weapon = uint8_t(g_player.specialWeaponMode != 0);
    state.english = uint8_t(g_englishVersion != 0);
    ui_screens::link_mark(4, ui_screens::kSubScreen, kStatus, &state, sizeof(state));
    return 1;
}

extern "C" int SubScreenUIPointedChoice(int level)
{
    if (g_active.level != level || g_pointed_choice < 0) {
        return -1;
    }
    const int pointed = g_pointed_choice;
    if (!g_confirm) {
        g_pointed_choice = -1;
    }
    return pointed;
}

extern "C" int SubScreenUIPointedItem(int* row, int* column)
{
    if (g_pointed_row < 0) {
        return 0;
    }
    *row = g_pointed_row;
    *column = g_pointed_column;
    if (!g_confirm) {
        g_pointed_row = g_pointed_column = -1;
    }
    return 1;
}

extern "C" int SubScreenUIListScroll(void)
{
    const int scroll = g_scroll;
    g_scroll = 0;
    return scroll;
}

extern "C" int SubScreenUIMapDrag(int* right, int* lower)
{
    // where the pointer was, and what is left of a pixel the map hasn't moved yet
    static bool dragging = false;
    static float last_x = 0, last_y = 0, rest_x = 0, rest_y = 0;
    const game_input::Pointer& pointer = game_input::pointer();
    const MapScreen& map = g_mapScreenState;
    const bool over = pointer.over && pointer.x >= map.windowX && pointer.x < map.windowX + map.windowW &&
                      pointer.y >= map.windowY && pointer.y < map.windowY + map.windowH;
    if (pointer.clicked && over) {
        dragging = true;
        last_x = pointer.x;
        last_y = pointer.y;
        rest_x = rest_y = 0;
    }
    dragging = dragging && pointer.held;
    if (over || dragging) {
        game_input::want_hand();
    }
    *right = *lower = 0;
    if (!dragging) {
        return 0;
    }
    const float x = pointer.x - last_x + rest_x, y = pointer.y - last_y + rest_y;
    *right = int(std::trunc(x));
    *lower = int(std::trunc(y));
    rest_x = x - float(*right);
    rest_y = y - float(*lower);
    last_x = pointer.x;
    last_y = pointer.y;
    return 1;
}
