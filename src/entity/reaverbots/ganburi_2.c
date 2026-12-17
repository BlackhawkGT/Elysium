#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "wrapped_weapon_updates.h"

/* 0x800F038C */
void Ganburi_Despawn(Actor *self)
{
    int spawnFlag = (signed char)self->spawn.settings.spawnSetting;
    if ((spawnFlag & 0x80) != 0) {
        ClearGameFlag(g_ganburiAliveFlags[spawnFlag & 0x7f]);
    }
    RemoveActor(self);
}
