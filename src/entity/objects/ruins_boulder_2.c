#include "entity.h"
#include "struct_copies.h"

extern void (*g_ruinsBoulderStates[])(Model *self);

/* 0x800F8954 */
void UpdateRuinsBoulder(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ruinsBoulderStates[self->state](self);
}
