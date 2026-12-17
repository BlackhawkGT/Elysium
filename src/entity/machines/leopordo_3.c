#include "entity.h"
#include "game_functions.h"
#include "machine_functions.h"
#include "tanks.h"
#include "random.h"
#include "flag_names.h"
#include "leopordo_steps.h"

/* 0x800EE144 */
void Leopordo_PlayAnimationThenChooseState(Actor *self)
{
    BonneTankData *data = BONNE_TANK_DATA(self);
    uint32_t random;
    if (self->phase == 0) {
        data->actionFlags = TANK_NO_RIDING | TANK_IGNORES_DAMAGE;
        data->moveFlags &= ~0xc1;
        random = NEXT_RANDOM2();
        data->turnSide ^= random & 1;
        *(volatile uint8_t *)(&self->animation) = 1;
        ENTITY_START_PHASE(self, 1);
    } else {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            NEXT_RANDOM2();
            data->sightDelay = g_leopordoSightDelays[g_randomSeed & 0xf];
            Leopordo_ChooseStateByDistance(self);
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}
