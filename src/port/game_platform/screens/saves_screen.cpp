#include "game_platform/screens/saves_screen.h"

#include "game_platform/files/save_cards.h"
#include "game_platform/game_input.h"
#include "game_platform/game_prefix.h"
#include "game_platform/prefix/save_list.h"
#include "game_platform/screens/menu_look.h"
#include "game_platform/screens/menu_words.h"
#include "game_platform/text/message_text.h"
#include "platform/memory_card_image.h"

#include <algorithm>
#include <cstdio>
#include <string>
#include <utility>
#include <vector>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "game_functions.h"
#include "game_globals.h"
#include "load_game_card_scan.h"
#include "message_data.h"
#include "sound_names.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

using namespace menu_look;
using namespace list_screen;
using namespace menu_words;

struct Save {
    int slot;
    std::u16string number, place, time;
    bool chosen = false;
};

constexpr int kTop = 38, kButtonsY = 148;
constexpr int kGap = 2;
constexpr int kNumberWidth = 22, kTimeWidth = 54;
constexpr int kNumberX = kRowLeft + kBoxHeight + kGap;
constexpr int kPlaceX = kNumberX + kNumberWidth + kGap;
constexpr int kTimeX = kRowRight - kTimeWidth;
constexpr int kPlaceWidth = kTimeX - kGap - kPlaceX;

enum class Button { kNone, kImport, kExportUs, kExportJapanese };
struct ButtonWords {
    Button button;
    Words name, help;
};
constexpr ButtonWords kButtons[] = {
    {Button::kImport, kImport, kImportHelp},
    {Button::kExportUs, kExportUs, kExportUsHelp},
    {Button::kExportJapanese, kExportJapanese, kExportJapaneseHelp},
};
constexpr int kButtonGap = 3, kButtonWidth = (kRowRight - kRowLeft - 2 * kButtonGap) / 3;

bool g_open = false;
std::vector<Save> g_saves;
MenuList g_list = list(kTop);
bool g_drawn = false;
Button g_button = Button::kNone;
bool g_importing = false;
int g_slide = 0;
TypedHelp g_help;

std::u16string play_time(uint32_t time)
{
    const unsigned seconds = time / 60;
    char text[16];
    const int length =
        std::snprintf(text, sizeof(text), "%02u:%02u:%02u", seconds / 3600, seconds / 60 % 60, seconds % 60);
    return std::u16string(text, text + length);
}

int saves_chosen()
{
    return int(std::count_if(g_saves.begin(), g_saves.end(), [](const Save& save) { return save.chosen; }));
}

bool can_choose(const Save& save)
{
    return save.chosen || saves_chosen() < memory_card_image::kSaveSlots;
}

bool usable(Button button)
{
    return button == Button::kImport || saves_chosen() > 0;
}

std::u16string_view current_help()
{
    if (const std::u16string_view ended = save_cards::message(); !ended.empty()) {
        return ended;
    }
    return in_text_language(g_button != Button::kNone && usable(g_button) ? kButtons[int(g_button) - 1].help
                                                                          : kSelectSaves);
}

void read_saves()
{
    RefreshSaveSlots();
    g_saves.clear();
    for (int slot = 0; slot <= HighestSaveSlot(); ++slot) {
        SaveSlotSummary summary;
        if (ReadSaveSummary(slot, &summary)) {
            const std::string number = std::to_string(slot + 1);
            const uint8_t* const places = reinterpret_cast<const uint8_t*>(g_destinationNames);
            g_saves.push_back({slot, std::u16string(number.begin(), number.end()),
                               message_text::words(places + g_destinationNames[summary.info.fields.location]),
                               play_time(summary.playTime)});
        }
    }
    g_list.reset();
}

void choose_button(Button button)
{
    if (button != g_button) {
        g_button = button;
        save_cards::clear_message();
        PlayGameSound(SOUND_MENU_CURSOR);
    }
}

void choose_row(int row, int way = 0)
{
    if (g_button == Button::kNone && row == g_list.row) {
        return;
    }
    g_button = Button::kNone;
    g_list.choose(row, way);
    save_cards::clear_message();
    PlayGameSound(SOUND_MENU_CURSOR);
}

void act()
{
    bool done = true;
    if (g_button == Button::kNone) {
        Save& save = g_saves[size_t(g_list.row)];
        done = can_choose(save);
        save.chosen = !save.chosen && done;
    } else if (g_button == Button::kImport) {
        save_cards::start_import();
        g_importing = true;
    } else if (usable(g_button)) {
        std::vector<int> slots;
        for (const Save& save : g_saves) {
            if (save.chosen) {
                slots.push_back(save.slot);
            }
        }
        save_cards::start_export(std::move(slots), g_button == Button::kExportJapanese);
    } else {
        done = false;
    }
    PlayGameSound(done ? SOUND_MENU_CONFIRM : SOUND_MENU_CANCEL);
}

int button_x(Button button)
{
    return kRowLeft + (int(button) - 1) * (kButtonWidth + kButtonGap);
}

void use_pointer()
{
    const game_input::Pointer& pointer = game_input::pointer();
    const int rows = int(g_saves.size());
    if (pointer.wheel != 0 && rows > 0) {
        choose_row(std::clamp(g_list.row - pointer.wheel, 0, rows - 1));
    }
    if (pointer.back) {
        saves_screen::close();
        PlayGameSound(SOUND_MENU_CANCEL);
        return;
    }
    if (!pointer.over) {
        return;
    }
    const auto points_at = [&](int x, int y, int width) {
        const bool there = inside(pointer.x, pointer.y, x, y, width, kBoxHeight);
        if (there) {
            game_input::want_hand();
        }
        return there && (pointer.moved || pointer.clicked);
    };
    bool chosen = false;
    for (const ButtonWords& words : kButtons) {
        if (points_at(button_x(words.button), kButtonsY, kButtonWidth)) {
            choose_button(words.button);
            chosen = true;
        }
    }
    if (inside(pointer.x, pointer.y, kListLeft, kTop - 1, kListWidth, kListHeight)) {
        const int end = g_list.end_in_view(rows);
        for (int r = g_list.first_in_view(); r < end; ++r) {
            if (points_at(kRowLeft, g_list.y(r), kRowRight - kRowLeft)) {
                choose_row(r);
                chosen = true;
                break;
            }
        }
    }
    if (chosen && pointer.clicked) {
        act();
    }
}

}  // namespace

namespace saves_screen {

void open()
{
    g_open = true;
    read_saves();
    save_cards::clear_message();
    g_list.arrow = 0;
    g_drawn = false;
    g_button = g_saves.empty() ? Button::kImport : Button::kNone;
    g_slide = 0;
    g_help.clear();
}

void close()
{
    g_open = false;
}

bool is_open()
{
    return g_open;
}

void run()
{
    g_list.run();
    if (save_cards::under_way()) {
        return;
    }
    if (std::exchange(g_importing, false) && !save_cards::message().empty()) {
        read_saves();
    }
    const auto [confirm, cancel, pressed, down, across] = menu_pad(g_slide, false);
    if (down != 0) {
        // The buttons come after the last row
        const int rows = int(g_saves.size());
        const int next = ((g_button == Button::kNone ? g_list.row : rows) + down + rows + 1) % (rows + 1);
        if (next < rows) {
            choose_row(next, down);
        } else {
            choose_button(Button::kImport);
        }
    } else if (across != 0 && g_button != Button::kNone) {
        choose_button(Button(std::clamp(int(g_button) + across, int(Button::kImport), int(Button::kExportJapanese))));
    }
    if (pressed & confirm) {
        act();
        return;
    }
    if (pressed & cancel) {
        close();
        PlayGameSound(SOUND_MENU_CANCEL);
        return;
    }
    use_pointer();
}

void draw(SubScreenMenu* menu)
{
    const int rows = int(g_saves.size()), slide = g_list.slide(g_drawn);
    g_drawn = true;
    Group shapes;
    list_screen::draw(menu, shapes, g_list, rows);
    for (const ButtonWords& words : kButtons) {
        const bool lit = usable(words.button);
        boxed_word(shapes, button_x(words.button), kButtonsY, kButtonWidth, lit ? kBox : kDim,
                   in_text_language(words.name), lit ? kBoxText : kDimText, g_button == words.button);
    }

    CutOffRows listed(kListLeft, kTop - 1, kListWidth, kListHeight, slide);
    for (int r = g_list.first_in_view(); r < g_list.end_in_view(rows); ++r) {
        const Save& save = g_saves[size_t(r)];
        const int y = g_list.y(r);
        const bool lit = can_choose(save);
        const uint32_t box = lit ? kBox : kDim, text = lit ? kBoxText : kDimText;
        row_bar(listed, kBarLeft, kBarRight, y);
        boxed_word(listed, kRowLeft, y, kBoxHeight, save.chosen ? kLit : kDim, save.chosen ? u"✓" : u"", kLitText);
        boxed_word(listed, kNumberX, y, kNumberWidth, box, save.number, text);
        boxed_word(listed, kPlaceX, y, kPlaceWidth, lit ? kLabel : kDim, save.place, lit ? kLabelText : kDimText,
                   g_button == Button::kNone && r == g_list.row);
        boxed_word(listed, kTimeX, y, kTimeWidth, box, save.time, text);
    }
    listed.link();

    g_help.show(std::u16string(current_help()));
    draw_help(g_help);
    shapes.link(4);
}

}  // namespace saves_screen
