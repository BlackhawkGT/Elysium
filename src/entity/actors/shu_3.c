#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "small_actors.h"

/* 0x800F82F4 */
int CheckShuHit(Actor *self)
{
    uint32_t hit = SHU_DATA(self)->faceData.collision.hit.flags;
    int damage = hit & 0xfff;
    ShuData *data = SHU_DATA(self);
    if (damage != 0 && (hit & 0x75c0000) != 0) {
        if ((hit & (HIT_KNOCKDOWN | HIT_HEAVY)) != 0) {
            AdjustReputation(-(g_entityStats[self->type]->secondAttackDamageData.heavyHitReputationCost << 2));
        } else if ((hit & HIT_FROM_PLAYER) != 0) {
            AdjustReputation(-(g_entityStats[self->type]->typeValues.shu.hitReputationCost << 2));
        }
        if ((hit & 0x7000000) == 0) {
            /* The tint uses the previous total; damage wraps at 16 bits. */
            if (data->damageTaken >= 60) {
                self->tint = 0x3def;
            } else {
                self->tint = ENTITY_TINT_FLASH;
            }
            data->damageTaken += damage;
        }
        data->savedHeading = data->faceData.collision.hitHeading;
        return 1;
    }
    return 0;
}
