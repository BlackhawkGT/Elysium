#include "entity.h"

/* 0x800E9504 */
int AccelerateForwardToLimit(EntityBody *self, int limit)
{
    if (self->velocity.z < limit) {
        self->velocity.z += self->acceleration.z;
        return 0;
    }
    self->velocity.z = limit;
    return 1;
}
