#include "game_platform/files/save_cards.h"

#include "game_platform/files/game_data.h"
#include "game_platform/screens/menu_words.h"
#include "ui/file_choice.h"

#include <utility>

namespace save_cards {
namespace {

using namespace menu_words;
using game_data::CardResult;

enum class Step { kNone, kAsked, kChoosing, kUnderWay };

constexpr SDL_DialogFileFilter kImportFilters[] = {
    {"PS1 memory cards and saves (.mcd, .mcr, .srm, .mcs)", "mcd;mcr;srm;mcs"},
    {"All files", "*"},
};
constexpr SDL_DialogFileFilter kExportFilters[] = {
    {"PS1 memory cards (.mcd, .mcr, .srm)", "mcd;mcr;srm"},
};

SDL_Window* g_window = nullptr;
FileChoice g_choice;
Step g_step = Step::kNone;
std::vector<int> g_slots;  // empty for an import
bool g_japanese = false;
Words g_message;

}  // namespace

void connect(SDL_Window* window)
{
    g_window = window;
}

void start_import()
{
    g_slots.clear();
    g_step = Step::kAsked;
}

void start_export(std::vector<int> slots, bool japanese)
{
    g_slots = std::move(slots);
    g_japanese = japanese;
    g_step = Step::kAsked;
}

bool under_way()
{
    return g_step != Step::kNone;
}

std::u16string_view message()
{
    return in_text_language(g_message);
}

void clear_message()
{
    g_message = {};
}

void update()
{
    const bool importing = g_slots.empty();
    std::filesystem::path card;
    if (g_step == Step::kAsked) {
        g_step = Step::kChoosing;
        if (importing) {
            g_choice.open(g_window, kImportFilters);
        } else {
            g_choice.save(g_window, kExportFilters, g_japanese ? "Rockman DASH 2.mcd" : "Mega Man Legends 2.mcd");
        }
    } else if (g_step == Step::kChoosing && g_choice.take(card)) {
        if (card.empty()) {
            g_step = Step::kNone;
            return;
        }
        g_step = Step::kUnderWay;
        if (importing) {
            game_data::import_saves(card);
        } else {
            game_data::export_saves(card, g_slots, g_japanese);
        }
    } else if (g_step == Step::kUnderWay) {
        const CardResult result = game_data::last_card_result();
        if (result == CardResult::kUnderWay) {
            return;
        }
        g_step = Step::kNone;
        if (result == CardResult::kDone) {
            g_message = importing ? kImported : kExported;
        } else if (result == CardResult::kNothingNew) {
            g_message = kNoNewSaves;
        } else {
            g_message = importing ? kCouldNotImport : kCouldNotExport;
        }
    }
}

}  // namespace save_cards
