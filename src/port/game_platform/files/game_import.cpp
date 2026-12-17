#include "game_platform/files/game_import.h"

#include "game_platform/files/game_data.h"
#include "game_platform/text/text_tables.h"
#include "platform/data_folder.h"
#include "platform/settings.h"
#include "ui/background_import.h"

#include <SDL3/SDL.h>

#include <string>
#include <utility>

namespace game_import {
namespace {

SDL_Window* g_window = nullptr;
std::filesystem::path g_data_root;
FileChoice g_choice;
BackgroundImport g_import;
bool g_choosing = false;
bool g_picker_asked = false;
disc_import::Result g_last;
bool g_ended = false;
DataFolder g_discs[2];
DataFolder g_imported;
text_tables::DiscTables g_imported_text;

// On the import's thread, so the new disc's files are opened and read while the game goes on
void read_imported(disc_import::Result& result)
{
    std::string error;
    if (result.imported() && (!g_imported.open(g_data_root, result.region, error) ||
                              !text_tables::read(g_imported, g_imported_text, error))) {
        SDL_Log("The imported disc can't be used: %s", error.c_str());
        result.outcome = disc_import::Outcome::Failed;
        result.problem = disc_import::Problem::Damaged;
        result.message = error;
    }
}

}  // namespace

void connect(SDL_Window* window, const std::filesystem::path& data_root)
{
    g_window = window;
    g_data_root = data_root;
    g_import.after = read_imported;
}

void start()
{
    if (g_choosing || g_import.running) {
        return;
    }
    g_choosing = true;
    g_picker_asked = true;
}

bool choosing()
{
    return g_choosing;
}

bool copying()
{
    return g_import.running;
}

int percent()
{
    const uint64_t total = g_import.total, done = g_import.done;
    return total ? int(done * 100 / total) : 0;
}

const disc_import::Result* last()
{
    return g_ended ? &g_last : nullptr;
}

bool update()
{
    // The file picker has to open on the main thread, and start() is called from the game's code, which runs on another
    if (g_picker_asked) {
        g_picker_asked = false;
        choose_disc_image(g_window, g_choice);
    }
    std::filesystem::path image;
    if (g_choosing && g_choice.take(image)) {
        g_choosing = false;
        if (!image.empty()) {
            g_import.start(image, g_data_root);
        }
    }
    if (!g_import.running || !g_import.finished) {
        return false;
    }
    g_import.running = false;
    g_last = g_import.result;
    g_ended = true;
    // Nothing new when the game already uses this disc; one imported meanwhile with mml2-import comes in like a new one
    const Language language = g_last.region == Region::Us ? Language::kEnglish : Language::kJapanese;
    if (!g_last.imported() || game_data::imported(language)) {
        return false;
    }
    DataFolder& disc = g_discs[int(language)];
    disc = std::move(g_imported);
    text_tables::add(std::move(g_imported_text));
    game_data::add_disc(language, disc);
    return true;
}

void stop()
{
    g_import.cancel = true;
    if (g_import.thread.joinable()) {
        g_import.thread.join();
    }
}

}  // namespace game_import
