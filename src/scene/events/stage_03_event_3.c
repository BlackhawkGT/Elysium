#include "scene_data.h"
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
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "entity_allocators.h"

/* 0x800F4630 */
void SpawnStageUnits0F(EventScene *scene, SwirlPoint *points, int spawnCount)
{
    int i;
    int32_t liveCount;
    Unit *unit;
    SwirlPoint *to;
    SwirlPoint *from;
    int fromWeight;
    int toWeight;
    for (i = 0, liveCount = 0; i < 64; i++) {
        if (g_unitLiveMask[i >> 5] & POOL_SLOT_BIT(i & 0x1f)) {
            liveCount++;
        }
    }
    for (i = 0; i < spawnCount; i++) {
        if (liveCount >= 60) {
            break;
        }
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            unit->type = 0xF;
            unit->spawnFlags |= SPAWN_LATE_UPDATE;
            unit->variant = 1;
            from = points + ((i + scene->counter) & 3);
            to = points + ((i + scene->counter + 1) & 3);
            fromWeight = g_sinTable64[(scene->counter + i * 16) & 0x3f] >> 4;
            toWeight = 256 - fromWeight;
            unit->position.x = (from->x * fromWeight + to->x * toWeight) >> 8;
            unit->position.y = (from->y * fromWeight + to->y * toWeight) >> 8;
            unit->position.z = (from->z * fromWeight + to->z * toWeight) >> 8;
            unit->extra.size = (g_cosTable64[(scene->counter + i * 16) & 0x3f] >> 8) + 384;
            unit->spawn.settings.spawnSetting = (g_sinTable64[(scene->counter - (i << 4)) & 0x3f] >> 9) + from->w;
            unit->spawn.settings.spawnSetting2 = (g_sinTable64[(scene->counter + i * 16) & 0x3f] >> 8) + 0x40;
            unit->spawn.settings.spawnSetting3 = 0;
            unit->spawn.settings.spawnSetting4 = (g_cosTable64[(scene->counter - (i << 4)) & 0x3f] >> 10) + 0x10;
            liveCount++;
        }
    }
}
