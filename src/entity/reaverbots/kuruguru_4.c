#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "giwan_kuruguru.h"
#include "scalar_types.h"

/* 0x800ED170 */
void Kuruguru_TurnAround(Actor *self)
{
    int turnLeft;
    KuruguruData *data = KURUGURU_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->animation = 2;
        ENTITY_START_PHASE(self, 1);
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->acceleration = 0;
        data->moveHeading = self->rotation.heading + ANGLE_180 & ANGLE_MASK;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->moveHeading, 128);
    if (turnLeft == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}
