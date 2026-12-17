#include "entity.h"
#include "struct_copies.h"

extern void (*g_rotatingIceBladesStates[])(Model *self);

/* 0x800F91A8 */
void UpdateRotatingIceBlades(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_rotatingIceBladesStates[self->state](self);
}
