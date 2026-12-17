#include "entity.h"
#include "struct_copies.h"

extern void (*g_paperAirplaneStates[])(Model *self);

/* 0x800EB930 */
void UpdatePaperAirplane(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_paperAirplaneStates[self->state](self);
}
