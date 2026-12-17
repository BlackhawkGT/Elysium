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
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
void GalgalfummiArena_SpawnBalfura();
void GalgalfummiArena_SpawnOtomarn();


/* 0x800FFDF4 */
void GalgalfummiArenaController_SpawnEnemiesUntilCleared(SmallEntity *self)
{
    int flags, index, timer;
    if (!(self->spawn.settings.spawnSetting & GALGALFUMMI_ARENA_BALFURA_PRESENT)) {
        timer = self->spawn.settings.spawnSetting2 - 1;
        self->spawn.settings.spawnSetting2 = timer;
        if ((signed char)timer == 0)
            GalgalfummiArena_SpawnBalfura(self);
    }
    for (index = 0; index < 4; ++index) {
        flags = *(signed char *)&self->spawn.settings.spawnSetting;
        if (!(flags & (1 << (index + 4)))) {
            timer = self->spawn.settings.spawnSetting3 - 1;
            self->spawn.settings.spawnSetting3 = timer;
            if ((signed char)timer == 0)
                GalgalfummiArena_SpawnOtomarn(self, index);
            break;
        }
    }
    if (self->statsRow && (self->spawn.settings.spawnSetting & GALGALFUMMI_ARENA_BOSS_DEFEATED)) {
        SetGameFlag(FLAG_MOTHER_ZONE_A_AREA2_CLEARED);
        ++self->state;
    }
}
