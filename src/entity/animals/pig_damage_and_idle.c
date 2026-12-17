#include "carryable_actor_data.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "sound_names.h"

/* 0x800EB8B8 */
int Pig_Variant1_ApplyDamage(Actor *self)
{
    CarryableActorData *data = PIG_DATA(self);
    CarryableActorData *deadData = PIG_DATA(self);
    uint32_t damage;

    if (self->life >= 0) {
        damage = data->parentData.collision.hit.flags & HIT_DAMAGE;
        if (damage != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            data->headingData.heading = data->parentData.second.hit.x;
            if (AddEntityLife(self, -damage) != 0) {
                return 2;
            }
            return 1;
        }
    } else {
        damage = deadData->parentData.collision.hit.flags & HIT_DAMAGE;
        if (damage != 0) {
            deadData->headingData.heading = deadData->parentData.second.hit.x;
            if ((deadData->parentData.collision.hit.flags & HIT_STRENGTH_RESULT) != 0) {
                if ((deadData->parentData.collision.hitDirection & 0xffff0000) != 0) {
                    PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                    return 4;
                }
            } else {
                return 1;
            }
        }
    }
    return 0;
}
