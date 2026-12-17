#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "inmii_steps.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "random.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"

/* 0x800EF7CC */
uint32_t Inmii_TakeDamage(Actor *self)
{
    int lifeLost;
    int died;
    uint32_t damage;
    InmiiData *data = INMII_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->hitHeadingCopy = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            lifeLost = damage;
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}
