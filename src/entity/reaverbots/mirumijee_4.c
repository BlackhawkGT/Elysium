#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "mirumijee_matrix_battery.h"
#include "scalar_types.h"

/* 0x800F5EA8 */
void Mirumijee_WalkForward(Actor *self)
{
    MirumijeeData *data = MIRUMIJEE_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    self->velocity.z = -80;
    *(uint32_t *)&self->velocity = 0;
    self->acceleration.z = 0;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
    PickMirumijeeRandomState(self);
}
