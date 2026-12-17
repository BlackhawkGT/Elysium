#include "zimmerman_glyde_gun.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "sound_names.h"

/* 0x800F0410 */
uint32_t GlydeMachineGun_TakeDamage(Actor *self)
{
    int died;
    uint32_t damage;
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0 && (data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK | HIT_STRENGTH_RESULT)) != 0) {
        data->lastHitHeading = data->hitHeading;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}
