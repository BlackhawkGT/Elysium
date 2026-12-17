#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_spawner_data.h"
#include "stage_data.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_resource_bits.h"

/* 0x800FEC08 */
int MandaRuinsBSpawner_SpawnFrongelPair(FrongelPairSpawn *pair)
{
    SpawnSpot spot;
    int flags = pair->spawnFlags;
    int secondFlagSet = IsStageFlagSet(pair->secondFlag);
    int firstFlagSet = IsStageFlagSet(pair->firstFlag);
    if ((secondFlagSet | firstFlagSet) == 0) {
        return SpawnCountedFrongel(&pair->x, flags | 0x61, pair->setting, pair->secondFlag)[2];
    }
    spot = *(SpawnSpot *)pair;
    spot.x += pair->offsetX;
    spot.z += pair->offsetZ;
    if (firstFlagSet == 0) {
        SpawnCountedFrongel(&spot.x, flags | 1, pair->setting, pair->firstFlag);
    }
    if (secondFlagSet == 0) {
        SpawnCountedFrongel(&spot.x, flags | 1, pair->setting, pair->secondFlag);
    }
    return 0;
}
