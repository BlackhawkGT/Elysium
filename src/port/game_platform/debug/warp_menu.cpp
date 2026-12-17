#include "game_platform/debug/warp_menu.h"

#include "game_platform/game_frame.h"
#include "game_platform/screens/list_menu.h"
#include "game_platform/generated/stage_areas.h"
#include "game_platform/text/text_tables.h"
#include "game_platform/debug/warps.h"
#include "platform/file_writing.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <optional>
#include <sstream>
#include <utility>
#include <vector>

#include "game_platform/game_objects.h"

extern "C" {
#include "game_globals.h"
}

namespace warp_menu {
namespace {

// A place MegaMan came into an area at, with the stage and area, his place in whole units and the way he faced
// (4096 a turn)
struct Spot {
    int stage, area, x, y, z, angle;
};

// The areas of one place, by their names in the sub-screen's tables
struct Area {
    int stage, area;
    std::string part;
};
struct Place {
    std::string name;
    std::vector<Area> areas;
};

std::vector<Place> g_places;
std::vector<Spot> g_spots;  // the newest first
constexpr size_t kMostSpots = 64;
constexpr int kSameSpot = 256;  // two kept places of one area this close together count as one
std::optional<FileWriter> g_writer;  // of the kept places' file, once it was read
// The category is -1 for the list of places, 0 for the kept places, then each place
list_menu::MenuState g_menu;
unsigned g_area = 0xFFFF;  // the area of the last frame, and whether its place is kept yet
bool g_area_kept = true;
// The keys the menu takes; the game waits after the menu closes until they are let go, since it reads the
// keyboard as it is
const SDL_Scancode kMenuKeys[] = {SDL_SCANCODE_F2,       SDL_SCANCODE_UP,     SDL_SCANCODE_DOWN,
                                  SDL_SCANCODE_RETURN,   SDL_SCANCODE_KP_ENTER, SDL_SCANCODE_ESCAPE,
                                  SDL_SCANCODE_BACKSPACE, SDL_SCANCODE_PAGEUP, SDL_SCANCODE_PAGEDOWN};

void save()
{
    if (!g_writer) {
        return;
    }
    std::string text = "# Places the warp menu (F2) goes to: stage (hex), area, x, y, z, angle (4096 a turn)\n";
    for (const Spot& spot : g_spots) {
        char line[96];
        std::snprintf(line, sizeof(line), "%02X %d %d %d %d %d\n", spot.stage, spot.area, spot.x, spot.y, spot.z,
                      spot.angle);
        text += line;
    }
    g_writer->save(std::move(text));
}

// Every area the game can enter, by place. The debug room's second area is left out, since its props have no
// models and drawing them crashes.
void find_places()
{
    if (!g_places.empty()) {
        return;
    }
    for (int stage = 0; stage < STAGE_COUNT; ++stage) {
        for (int area = 0; area < g_stageAreas[stage].count; ++area) {
            if (!AreaEntrance(stage, area) || (stage == 0 && area == 1)) {
                continue;
            }
            std::string name = text_tables::place_name(stage, area), part;
            if (const size_t comma = name.find(", "); comma != std::string::npos) {
                part = name.substr(comma + 2);
                name.resize(comma);
            }
            if (stage == 0 && area == 0) {
                part = "Debug room";
            }
            if (name.empty()) {
                name = "Other";
            }
            auto place = std::find_if(g_places.begin(), g_places.end(), [&](const Place& p) { return p.name == name; });
            if (place == g_places.end()) {
                place = g_places.insert(g_places.end(), Place{name, {}});
            }
            place->areas.push_back({stage, area, part});
        }
    }
    std::sort(g_places.begin(), g_places.end(), [](const Place& a, const Place& b) {
        return (a.name == "Other") != (b.name == "Other") ? b.name == "Other" : a.name < b.name;
    });
}

// What the list shows now, the categories or the rows of one after ".."
int row_count()
{
    if (g_menu.category < 0) {
        return 1 + int(g_places.size());
    }
    return 1 + (g_menu.category == 0 ? int(g_spots.size()) : int(g_places[size_t(g_menu.category - 1)].areas.size()));
}

std::string stage_and_area(int stage, int area)
{
    char text[16];
    std::snprintf(text, sizeof(text), "%02X/%d", stage, area);
    return text;
}

std::string describe(int index)
{
    if (g_menu.category < 0) {
        return index == 0 ? "Recent" : g_places[size_t(index - 1)].name;
    }
    if (index == 0) {
        return "..";
    }
    if (g_menu.category == 0) {
        const Spot& spot = g_spots[size_t(index - 1)];
        const std::string name = text_tables::place_name(spot.stage, spot.area);
        return (name.empty() ? "" : name + "  ") + stage_and_area(spot.stage, spot.area);
    }
    const Area& area = g_places[size_t(g_menu.category - 1)].areas[size_t(index - 1)];
    return (area.part.empty() ? "" : area.part + "  ") + stage_and_area(area.stage, area.area);
}

void choose()
{
    const int choice = g_menu.list.choice();
    if (g_menu.category < 0) {
        g_menu.top_choice = choice;
        g_menu.category = choice;
        g_menu.list.set_choice(row_count() > 1 ? 1 : 0, row_count());
        return;
    }
    if (choice == 0) {
        g_menu.back(row_count());
        return;
    }
    if (!CanWarp()) {
        g_menu.message = "Not in play";
        return;
    }
    if (g_menu.category == 0) {
        const Spot& spot = g_spots[size_t(choice - 1)];
        WarpToSpot(spot.stage, spot.area, spot.x, spot.y, spot.z, spot.angle);
    } else {
        const Area& area = g_places[size_t(g_menu.category - 1)].areas[size_t(choice - 1)];
        WarpToEntrance(area.stage, area.area);
    }
    g_menu.close();
}

}  // namespace

void load(const std::string& path)
{
    g_writer.emplace(path, [](const std::string& why) { SDL_Log("%s", why.c_str()); });
    g_spots.clear();
    std::ifstream file(path);
    for (std::string line; std::getline(file, line) && g_spots.size() < kMostSpots;) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::istringstream columns(line);
        std::string stage;
        Spot spot{};
        if (columns >> stage >> spot.area >> spot.x >> spot.y >> spot.z >> spot.angle) {
            spot.stage = int(std::strtol(stage.c_str(), nullptr, 16));
            g_spots.push_back(spot);
        }
    }
}

void note_frame()
{
    const unsigned area = unsigned(g_gameplayState.location.bytes.stage) << 8 | g_gameplayState.location.bytes.area;
    if (area != g_area) {
        g_area = area;
        g_area_kept = false;
    }
    if (g_area_kept || !CanWarp()) {
        return;
    }
    g_area_kept = true;
    const Spot spot{g_gameplayState.location.bytes.stage,           g_gameplayState.location.bytes.area,
                    g_player.position.components.x.parts.units, g_player.position.components.y.parts.units,
                    g_player.position.components.z.parts.units, int(uint16_t(g_player.rotation.heading))};
    g_spots.erase(std::remove_if(g_spots.begin(), g_spots.end(),
                                 [&](const Spot& kept) {
                                     return kept.stage == spot.stage && kept.area == spot.area &&
                                            std::abs(kept.x - spot.x) < kSameSpot &&
                                            std::abs(kept.y - spot.y) < kSameSpot &&
                                            std::abs(kept.z - spot.z) < kSameSpot;
                                 }),
                  g_spots.end());
    g_spots.insert(g_spots.begin(), spot);
    if (g_spots.size() > kMostSpots) {
        g_spots.resize(kMostSpots);
    }
    save();
}

bool is_open()
{
    return g_menu.open;
}

bool handle(const SDL_Event& event)
{
    const bool key_down = event.type == SDL_EVENT_KEY_DOWN;
    const SDL_Keycode key = key_down ? event.key.key : SDLK_UNKNOWN;
    if (!g_menu.open) {
        if (key == SDLK_F2 && !event.key.repeat) {
            find_places();
            g_menu.open = true;
            g_menu.message.clear();
            g_menu.list.set_choice(g_menu.list.choice(), row_count());
            return true;
        }
        return false;
    }
    const list_menu::ListMenu::Action action = g_menu.list.handle(event, row_count());
    if (action == list_menu::ListMenu::Action::kClicked) {
        choose();
    } else if ((key == SDLK_RETURN || key == SDLK_KP_ENTER) && !event.key.repeat) {
        choose();
    } else {
        g_menu.leave(action, event, SDLK_F2, row_count());
    }
    return key_down || action != list_menu::ListMenu::Action::kNone;
}

bool holds_game()
{
    return g_menu.holds_game(kMenuKeys);
}

void draw(VulkanRenderer& renderer)
{
    if (g_menu.open) {
        const std::string title = g_menu.category < 0    ? "Warp"
                                  : g_menu.category == 0 ? "Warp: Recent"
                                                    : "Warp: " + g_places[size_t(g_menu.category - 1)].name;
        g_menu.list.draw(renderer, title, "Enter/click: go   Esc/right click: back   F2: close", row_count(), describe,
                    g_menu.message);
    }
}

}  // namespace warp_menu
