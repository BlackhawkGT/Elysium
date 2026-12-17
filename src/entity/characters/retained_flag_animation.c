#include "actor_animation_status.h"
#include "actor_state_views.h"
#include "entity_allocation_views.h"
#include "game_functions.h"
#include "klaymoor.h"

/* 0x800ED83C */
void PlayActorAnimationAfterAreaSignal(Actor *self)
{
    KlaymoorData *data = KLAYMOOR_DATA(self);

    switch (self->phase) {
        case 0:
            data->status = 0;
            ACTOR_STATE_DATA(self)->state.phaseAndSubPhase = 1;
            self->animation = 1;
            break;
        case 1:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 2;
            }
            break;
        case 2:
            if (ReadAreaSignal(data->wakeSignal, 2) != 0) {
                self->animation = 15;
                self->phase++;
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                ((ActorAllocationData *)self)->initialization.stateWord = 1;
                self->step = 6;
            }
            break;
    }
}
