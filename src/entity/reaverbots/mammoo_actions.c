#include "entity.h"
#include "mammoo.h"
#include "mammoo_phase_selection.h"
#include "random.h"

/* 0x800F08CC */
void Mammoo_ChooseMovementPhase(Actor *self, int16_t phase)
{
    int16_t turnSpeed;
    MammooData *data = MAMMOO_DATA(self);

    if (phase != 0)
        self->phase = phase;
    else
        self->phase = NEXT_RANDOM2() % 3 + 1;

    switch (self->phase) {
        case 1:
            data->work.charger.timer = (NEXT_RANDOM2() & 0x1f) + 80;
            self->animation = 2;
            self->velocity.z = -512;
            return;
        case 2:
            data->work.charger.timer = (NEXT_RANDOM2() & 0x1f) + 40;
            turnSpeed = 24;
            if ((g_randomSeed >> 5) & 1)
                turnSpeed = -24;
            self->turnSpeed = turnSpeed;
            self->animation = 8;
            return;
        case 3:
            data->work.charger.timer = (NEXT_RANDOM2() & 0x3f) + 100;
            self->animation = 0;
            return;
    }
}
