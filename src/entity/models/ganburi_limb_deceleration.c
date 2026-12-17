#include "entity.h"
#include "reaverbot_functions.h"

/* 0x800F35B8 */
void MoveGanburiLimbDecelerating(Model *limb)
{
    int16_t x = limb->velocity.x - limb->acceleration.x;
    int16_t y = limb->velocity.y - limb->acceleration.y;
    int16_t z = limb->velocity.z - limb->acceleration.z;

    limb->velocity.x = x;
    limb->velocity.y = y;
    limb->velocity.z = z;
    limb->position.components.x.value += x * 4096;
    limb->position.components.y.value += y * 4096;
    limb->position.components.z.value += z * 4096;
}

/* 0x800F3628 */
void SetGanburiLimbDeceleration(Model *self, int x, int y, int z, int duration)
{
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    x = (x * 32) / duration;
    y = (y * 32) / duration;
    z = (z * 32) / duration;
    self->acceleration.x = x / duration;
    self->acceleration.y = y / duration;
    self->acceleration.z = z / duration;
}
