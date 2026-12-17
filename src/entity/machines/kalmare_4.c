#include "angles.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machines_small.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800EE4C8 */
int Kalmare_ApplyDamage(Actor *self, uint32_t *hit)
{
    int result;
    int damage = *hit & HIT_DAMAGE;
    if ((*hit & HIT_FROM_PLAYER) != 0 && damage != 0) {
        result = 1;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (AddEntityLife(self, -damage)) {
            result = -1;
        }
    } else {
        result = 0;
    }
    return result;
}
