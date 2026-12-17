#pragma once

// MegaMan and the game's objects (actors, models, scene objects, effects, units and small entities) for C++
#include "game_platform/game_prefix.h"

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "entity.h"
#include "entity_spawn.h"
#include "gameplay_state.h"
#include "player_record.h"
#include "player_struct.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif
