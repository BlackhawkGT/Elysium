#include "entity.h"
#include "struct_copies.h"

extern void (*g_calincaRuinsAppearingFloorStates[])(Model *self);

/* 0x800FA768 */
void UpdateCalincaRuinsAppearingFloor(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_calincaRuinsAppearingFloorStates[self->state](self);
}
