#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "juraid.h"
#include "player_position_words.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "wrapped_weapon_updates.h"

/* 0x800E85A4 */
void Juraid_BrakeBeforeSpin(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    DecelerateToSpeedXZ(self, 768);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->previousAnimation = 0;
    }
    data->timer--;
    if (data->timer == 0) {
        ENTITY_START_PHASE(self, 2);
        self->spawn.settings.spawnSetting4 = 0;
    }
    data->spawnDust = 1;
}
