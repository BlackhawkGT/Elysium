#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machines_small.h"
#include "scalar_types.h"

/* 0x800EDE98 */
void Kalmare_FollowPlayer(Actor *self, KalmareData *data)
{
    int distance;
    int damageResult;
    Kalmare_TurnRelativeToPlayer(self, data);
    switch (self->phase) {
        case 0:
            data->timer = 384;
            self->animation = 0;
            self->animationPose = 0;
            self->phase++;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            MoveEntityWithMapCollision((struct EntityBody *)self);
    }
    distance = Kalmare_UpdateSpeedByDistance(self, data);
    Kalmare_HoverAboveFloor(self, data);
    if (Kalmare_TickCountdown(self, data) == 0) {
        if (TryPlayerLiftEntity(self, 0) != 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        }
        damageResult = Kalmare_ApplyDamage(self, &data->hit.flags);
        if (damageResult != 0) {
            if (damageResult > 0) {
                if (data->countdown == 0 && distance < 1024) {
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
            } else {
                ENTITY_START_STATE(self, 2);
                return;
            }
        } else {
            if (data->countdown == 0 && distance < 1024) {
                data->timer--;
                if (data->timer == 0) {
                    self->animation = 3;
                    self->animationPose = 0;
                    data->countdown = 1;
                    data->tickTimerData.tickTimer = 96;
                    return;
                }
            } else {
                data->timer = 384;
            }
        }
    }
}
