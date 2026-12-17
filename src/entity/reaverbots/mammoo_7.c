#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "work_point.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_variant4_steps.h"
#include "scalar_types.h"
#include "struct_copies.h"

/* 0x800EFF30 */
void Mammoo_Variant4_RunOut(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);

    switch (self->phase) {
        case 0:
            data->work.charger.timer = ((uint16_t)self->spawn.values.spawnValue << 4) / -self->velocity.z + 1;
            self->phase++;
            break;
        case 1:
            if (--data->work.charger.timer == 0) {
                LongVector vector;
                LongVector *moveVector;
                vector = BuildScaledAngleVector(data->work.home.heading, (uint16_t)self->spawn.values.spawnValue << 4);
                moveVector = &g_workVector;
                *moveVector = vector;
                self->position.components.x.value = (data->work.home.x << 16) + moveVector->x;
                self->position.components.z.value = (data->work.home.z << 16) + moveVector->z;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            } else {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            }
            break;
    }
}
