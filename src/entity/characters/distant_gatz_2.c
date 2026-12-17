#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "stage_data.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_allocators.h"

/* 0x800EB9A8 */
void SpawnCutsceneBattleEffectSet(Actor *owner, uint32_t kind)
{
    Unit *unit;
    LongVector ahead;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0xf;
        unit->spawn.settings.spawnSetting = owner->index;
        unit->extra.stopDistance = 0;
        if (kind < 2) {
            unit->variant = 8;
            unit->spawn.settings.spawnSetting2 = (char)kind;
            unit->spawn.settings.spawnSetting3 = 0;
            unit->spawn.settings.spawnSetting4 = 0;
            unit->position.x = 0;
            unit->position.y = 0;
            unit->position.z = 0;
            return;
        }
        ahead = RotateVectorYXZ(&owner->rotation, 0, 0, -1792);
        unit->variant = 9;
        unit->spawn.settings.spawnSetting2 = 0;
        unit->spawn.settings.spawnSetting3 = 0;
        unit->spawn.settings.spawnSetting4 = 0;
        unit->position.x = owner->position.components.x.parts.units + (ahead.x >> 16);
        unit->position.y = owner->position.components.y.parts.units + (ahead.y >> 16);
        unit->position.z = owner->position.components.z.parts.units + (ahead.z >> 16);
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 3;
            unit->type = 0xf;
            unit->spawnFlags |= SPAWN_LATE_UPDATE;
            unit->spawn.settings.spawnSetting = owner->index;
            unit->variant = 0xb;
            unit->position.x = owner->position.components.x.parts.units + (ahead.x >> 16);
            unit->position.y = owner->position.components.y.parts.units + (ahead.y >> 16);
            unit->position.z = owner->position.components.z.parts.units + (ahead.z >> 16);
        }
    }
}
