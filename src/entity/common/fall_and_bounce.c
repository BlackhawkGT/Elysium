#include "entity.h"
#include "game_functions.h"
#include "mirumijee_matrix_battery.h"

/* 0x800EF220 */
uint32_t MoveActorAndBounceOnContact(Actor *self, uint32_t heading)
{
    if ((MIRUMIJEE_DATA(self)->contact & 2) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}
