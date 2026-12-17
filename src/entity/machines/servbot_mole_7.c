#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "sound_names.h"

/* 0x800F61C0 */
uint32_t ServbotMole_TakeHit(Actor *self)
{
    int died;
    uint32_t damage;
    if ((g_servbotMoleData->statusData.status & 1) == 0 &&
        (damage = g_servbotMoleData->hit.flags & HIT_DAMAGE,
         (g_servbotMoleData->hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) &&
        damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if ((g_servbotMoleData->statusData.status & 4) == 0) {
            died = AddEntityLife(self, -damage);
            if (died != 0) {
                return 0xffffffff;
            }
        }
        return 1;
    }
    return 0;
}
