#include "game_platform/debug/spawn_menu.h"

#include "game_platform/game_frame.h"
#include "game_platform/objects.h"
#include "game_platform/debug/spawning.h"
#include "game_platform/debug/warps.h"
#include "game_platform/screens/list_menu.h"
#include "game_platform/generated/stage_areas.h"
#include "platform/portable_math.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "game_platform/game_objects.h"

extern "C" {
#include "game_globals.h"
#include "player.h"
}

namespace spawn_menu {
namespace {

// Something the menu can make, a spawn and whether one of the stage's spawn lists has it, which gives it a
// place of its own
struct Kind {
    EntitySpawn spawn{};
    bool placed = false;
    const char* name = "";
};

// Something the game made in the stage, as it was just before its first update. Its type is the stage's when
// its spawn flags say so, else a common one.
struct Kept {
    int list;
    bool stage;
    uint32_t kind;
    std::vector<uint8_t> object;
    int place[3];
    int player[3];
    int made = 0;
    const char* name = "";
};

struct Category {
    const char* name;
    uint8_t codes[2];  // the pool codes it lists, 0 for none
};
const Category kCategories[] = {
    {"Actors", {MAKE_ACTOR, 0}},
    {"Models", {MAKE_MODEL, MAKE_COMMON_MODEL}},
    {"Objects", {MAKE_OBJECT, 0}},
    {"Units", {MAKE_UNIT, MAKE_COMMON_UNIT}},
    {"Small entities", {MAKE_SMALL_ENTITY, 0}},
    {"Effects", {MAKE_EFFECT, 0}},
    {"Made", {0, 0}},
};
constexpr int kMade = 6;
const char* const kListNames[] = {"actor", "object", "model", "unit", "small entity", "effect"};

std::vector<Kind> g_kinds;
std::vector<Kept> g_kept;
// The generation of the object in each place of the lists when last looked at, and what the menu made that
// hasn't had its first update yet
std::unordered_map<const void*, uint32_t> g_seen;
std::vector<const void*> g_made;
int g_stage = -1;
bool g_on = false;
list_menu::MenuState g_menu;
std::vector<size_t> g_shown;  // the category's rows, in order
const SDL_Scancode kMenuKeys[] = {SDL_SCANCODE_F4,       SDL_SCANCODE_UP,        SDL_SCANCODE_DOWN,
                                  SDL_SCANCODE_LEFT,     SDL_SCANCODE_RIGHT,     SDL_SCANCODE_RETURN,
                                  SDL_SCANCODE_KP_ENTER, SDL_SCANCODE_SPACE,     SDL_SCANCODE_ESCAPE,
                                  SDL_SCANCODE_BACKSPACE, SDL_SCANCODE_PAGEUP,   SDL_SCANCODE_PAGEDOWN};
constexpr double kInFront = 0x400;

void player_place(int* place)
{
    place[0] = g_player.position.components.x.parts.units;
    place[1] = g_player.position.components.y.parts.units;
    place[2] = g_player.position.components.z.parts.units;
}

// A heading faces (-sin, -cos); the angle faces MegaMan
void in_front(int* place, int& angle)
{
    player_place(place);
    const int heading = uint16_t(g_player.rotation.heading) & 0xFFF;
    const double turn = double(heading) * portable_math::kGameAngleStep;
    place[0] -= int(std::lround(portable_math::sin(turn) * kInFront));
    place[2] -= int(std::lround(portable_math::cos(turn) * kInFront));
    angle = (heading + 0x800) & 0xFFF;
}

const StageAreas* current_stage()
{
    return g_gameplayState.location.bytes.stage < STAGE_COUNT ? &g_stageAreas[g_gameplayState.location.bytes.stage] : nullptr;
}

// Actors' and stage models' tables have a function for each subtype, the others one for each type
bool by_subtype(int code)
{
    return code == MAKE_ACTOR || code == MAKE_MODEL;
}

const TypeList* type_list(int code)
{
    const StageAreas* stage = current_stage();
    switch (code) {
    case MAKE_ACTOR:
        return stage ? &stage->types[STAGE_ACTOR_TYPES] : nullptr;
    case MAKE_MODEL:
        return stage ? &stage->types[STAGE_MODEL_TYPES] : nullptr;
    case MAKE_OBJECT:
        return stage ? &stage->types[STAGE_OBJECT_TYPES] : nullptr;
    case MAKE_UNIT:
        return stage ? &stage->types[STAGE_UNIT_TYPES] : nullptr;
    case MAKE_SMALL_ENTITY:
        return stage ? &stage->types[STAGE_SMALL_TYPES] : nullptr;
    case MAKE_EFFECT:
        return &g_commonTypes[COMMON_EFFECT_TYPES];
    case MAKE_COMMON_MODEL:
        return &g_commonTypes[COMMON_MODEL_TYPES];
    case MAKE_COMMON_UNIT:
        return &g_commonTypes[COMMON_UNIT_TYPES];
    }
    return nullptr;
}

const char* type_name(int code, int type, int subtype)
{
    if (const TypeList* types = type_list(code)) {
        for (int i = 0; i < types->count; ++i) {
            const TypeName& name = types->types[i];
            if (name.type == type && (!by_subtype(code) || name.subtype == subtype)) {
                return name.name;
            }
        }
    }
    return "?";
}

// The pool code of the type table an object of the game's runs from
int kept_code(const Kept& kept)
{
    switch (kept.list) {
    case OBJECT_ACTORS:
        return MAKE_ACTOR;
    case OBJECT_OBJECTS:
        return kept.stage ? MAKE_OBJECT : MAKE_EFFECT;
    case OBJECT_MODELS:
        return kept.stage ? MAKE_MODEL : MAKE_COMMON_MODEL;
    case OBJECT_UNITS:
        return kept.stage ? MAKE_UNIT : MAKE_COMMON_UNIT;
    case OBJECT_SMALL_ENTITIES:
        return MAKE_SMALL_ENTITY;
    default:
        return MAKE_EFFECT;
    }
}

auto what_it_makes(const EntitySpawn& spawn)
{
    return std::make_tuple(spawn.pool, spawn.spawnFlags, spawn.type, spawn.subtype, spawn.variant,
                           spawn.statsRow, spawn.settings[0], spawn.settings[1], spawn.settings[2],
                           spawn.settings[3]);
}

// Every type the stage and the common code have, each with the settings of the stage's spawns of it, or none
void find_kinds()
{
    std::vector<const EntitySpawn*> listed;
    if (const StageAreas* stage = current_stage()) {
        for (int area = 0; area < stage->count; ++area) {
            const auto* spawns = reinterpret_cast<const EntitySpawn*>(stage->areas[area]);
            for (int i = 0; spawns && i < 1024 && spawns[i].flags != SPAWN_LIST_END; ++i) {
                listed.push_back(&spawns[i]);
            }
        }
    }
    g_kinds.clear();
    for (const Category& category : kCategories) {
        for (const uint8_t code : category.codes) {
            const TypeList* types = code ? type_list(code) : nullptr;
            for (int i = 0; types && i < types->count; ++i) {
                const TypeName& type = types->types[i];
                bool placed = false;
                for (const EntitySpawn* spawn : listed) {
                    if (spawn->pool != code || spawn->type != type.type ||
                        (by_subtype(code) && spawn->subtype != type.subtype)) {
                        continue;
                    }
                    placed = true;
                    if (std::none_of(g_kinds.begin(), g_kinds.end(), [&](const Kind& kind) {
                            return what_it_makes(kind.spawn) == what_it_makes(*spawn);
                        })) {
                        Kind kind;
                        kind.spawn = *spawn;
                        kind.placed = true;
                        kind.name = type.name;
                        g_kinds.push_back(kind);
                    }
                }
                if (!placed) {
                    Kind kind;
                    // as the spawn lists make them
                    kind.spawn.flags = code >= MAKE_UNIT ? ENTITY_ACTIVE : ENTITY_ACTIVE | ENTITY_VISIBLE;
                    kind.spawn.pool = code;
                    kind.spawn.type = type.type;
                    kind.spawn.subtype = type.subtype;
                    kind.name = type.name;
                    g_kinds.push_back(kind);
                }
            }
        }
    }
    for (Kept& kept : g_kept) {
        kept.name = type_name(kept_code(kept), uint8_t(kept.kind), uint8_t(kept.kind >> 8));
    }
}

bool in_category(const Kind& kind, int category)
{
    const uint8_t* codes = kCategories[category].codes;
    return kind.spawn.pool == codes[0] || (codes[1] != 0 && kind.spawn.pool == codes[1]);
}

void list_category()
{
    g_shown.clear();
    if (g_menu.category == kMade) {
        for (size_t i = 0; i < g_kept.size(); ++i) {
            g_shown.push_back(i);
        }
        std::sort(g_shown.begin(), g_shown.end(), [](size_t a, size_t b) {
            const Kept &x = g_kept[a], &y = g_kept[b];
            const int names = std::strcmp(x.name, y.name);
            return names != 0 ? names < 0 : x.list != y.list ? x.list < y.list : x.kind < y.kind;
        });
        return;
    }
    for (size_t i = 0; i < g_kinds.size(); ++i) {
        if (in_category(g_kinds[i], g_menu.category)) {
            g_shown.push_back(i);
        }
    }
    std::sort(g_shown.begin(), g_shown.end(), [](size_t a, size_t b) {
        const Kind &x = g_kinds[a], &y = g_kinds[b];
        const int names = std::strcmp(x.name, y.name);
        return names != 0 ? names < 0 : what_it_makes(x.spawn) < what_it_makes(y.spawn);
    });
}

int category_size(int category)
{
    if (category == kMade) {
        return int(g_kept.size());
    }
    return int(std::count_if(g_kinds.begin(), g_kinds.end(), [&](const Kind& k) { return in_category(k, category); }));
}

int row_count()
{
    return g_menu.category < 0 ? int(std::size(kCategories)) : 1 + int(g_shown.size());
}

std::string describe(int index)
{
    char text[256];
    if (g_menu.category < 0) {
        std::snprintf(text, sizeof(text), "%s (%d)", kCategories[index].name, category_size(index));
        return text;
    }
    if (index == 0) {
        return "..";
    }
    const size_t at = g_shown[size_t(index - 1)];
    if (g_menu.category == kMade) {
        const Kept& kept = g_kept[at];
        std::snprintf(text, sizeof(text), "%s  %s %02X %02X %02X  x%d", kept.name, kListNames[kept.list],
                      unsigned(kept.kind & 0xFF), unsigned((kept.kind >> 8) & 0xFF),
                      unsigned((kept.kind >> 16) & 0xFF), kept.made);
    } else {
        const Kind& kind = g_kinds[at];
        std::snprintf(text, sizeof(text), "%s  %02X %02X %02X", kind.name, kind.spawn.type, kind.spawn.subtype,
                      kind.spawn.variant);
    }
    return text;
}

int code_list(int code)
{
    switch (code) {
    case MAKE_ACTOR:
        return OBJECT_ACTORS;
    case MAKE_OBJECT:
        return OBJECT_OBJECTS;
    case MAKE_EFFECT:
        return OBJECT_EFFECTS;
    case MAKE_UNIT:
    case MAKE_COMMON_UNIT:
        return OBJECT_UNITS;
    case MAKE_SMALL_ENTITY:
        return OBJECT_SMALL_ENTITIES;
    default:
        return OBJECT_MODELS;
    }
}

// In front of MegaMan, or at its own place, which is where its spawn list puts it or where the game made it
void spawn(bool own_place)
{
    const size_t at = g_shown[size_t(g_menu.list.choice() - 1)];
    int place[3], angle = 0;
    in_front(place, angle);
    bool made = false;
    int list = 0;
    if (g_menu.category == kMade) {
        const Kept& kept = g_kept[at];
        list = kept.list;
        int move[3] = {};
        if (!own_place) {
            place[1] += kept.place[1] - kept.player[1];
            for (int i = 0; i < 3; ++i) {
                move[i] = place[i] - kept.place[i];
            }
        }
        if (const void* copy = SpawnObjectCopy(kept.list, kept.object.data(), move[0], move[1], move[2])) {
            g_made.push_back(copy);
            made = true;
        }
    } else {
        const Kind& kind = g_kinds[at];
        if (own_place && kind.placed) {
            place[0] = kind.spawn.x;
            place[1] = kind.spawn.y;
            place[2] = kind.spawn.z;
            angle = kind.spawn.heading;
        }
        list = code_list(kind.spawn.pool);
        if (const void* object = SpawnObject(&kind.spawn, place[0], place[1], place[2], angle)) {
            g_made.push_back(object);
            made = true;
        }
    }
    if (made) {
        g_menu.close();
    } else {
        g_menu.message = std::string(kListNames[list]) + " list full";
    }
}

void choose(bool own_place)
{
    const int choice = g_menu.list.choice();
    if (g_menu.category < 0) {
        g_menu.top_choice = choice;
        g_menu.category = choice;
        list_category();
        g_menu.list.set_choice(row_count() > 1 ? 1 : 0, row_count());
        g_menu.message = g_shown.empty() ? "None" : "";
        return;
    }
    if (choice == 0) {
        g_menu.back(row_count());
    } else {
        spawn(own_place);
    }
}

void change_variant(int step)
{
    if (g_menu.category < 0 || g_menu.category == kMade || g_menu.list.choice() == 0) {
        return;
    }
    Kind& kind = g_kinds[g_shown[size_t(g_menu.list.choice() - 1)]];
    kind.spawn.variant = uint8_t(kind.spawn.variant + step);
}

}  // namespace

void turn_on()
{
    g_on = true;
}

void keep_object(const void* object, uint32_t generation)
{
    if (!g_on) {
        return;
    }
    const auto seen = g_seen.find(object);
    if (seen != g_seen.end() && seen->second == generation) {
        return;
    }
    g_seen[object] = generation;
    if (const auto made = std::find(g_made.begin(), g_made.end(), object); made != g_made.end()) {
        g_made.erase(made);
        return;
    }
    if (g_gameplayState.location.bytes.stage != g_stage) {
        g_stage = g_gameplayState.location.bytes.stage;  // another stage, so what the last one made is gone with its code
        g_kept.clear();
    }
    int size = 0;
    const int list = ObjectList(object, &size);
    if (list < 0) {
        return;
    }
    const auto* bytes = static_cast<const uint8_t*>(object);
    const auto* body = static_cast<const EntityBody*>(object);  // every list's objects begin alike
    const bool stage = (body->spawnFlags & SPAWN_STAGE_TYPE) != 0;
    const uint32_t kind = body->type | body->subtype << 8 | body->variant << 16 | uint32_t(body->statsRow) << 24;
    auto kept = std::find_if(g_kept.begin(), g_kept.end(), [&](const Kept& other) {
        return other.list == list && other.stage == stage && other.kind == kind;
    });
    if (kept == g_kept.end()) {
        kept = g_kept.insert(g_kept.end(), Kept{list, stage, kind, {}, {}, {}, 0, ""});
    }
    kept->object.assign(bytes, bytes + size);
    ObjectPlace(object, list, kept->place);
    player_place(kept->player);
    ++kept->made;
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
        if (key == SDLK_F4 && !event.key.repeat) {
            g_menu.open = true;
            g_menu.category = -1;
            find_kinds();
            g_menu.message.clear();
            g_menu.list.set_choice(g_menu.top_choice, row_count());
            return true;
        }
        return false;
    }
    const list_menu::ListMenu::Action action = g_menu.list.handle(event, row_count());
    if (action == list_menu::ListMenu::Action::kClicked) {
        choose((SDL_GetModState() & SDL_KMOD_SHIFT) != 0);
    } else if ((key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) && !event.key.repeat) {
        choose(key == SDLK_SPACE);
    } else if (key == SDLK_LEFT || key == SDLK_RIGHT) {
        change_variant(key == SDLK_RIGHT ? 1 : -1);
    } else {
        g_menu.leave(action, event, SDLK_F4, row_count());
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
        const std::string title =
            g_menu.category < 0 ? "Spawn" : std::string("Spawn: ") + kCategories[g_menu.category].name;
        g_menu.list.draw(renderer, title,
                    "Enter/click: in front   Space/shift-click: own place   Left/Right: variant   Esc: back",
                    row_count(), describe, g_menu.message);
    }
}

}  // namespace spawn_menu
