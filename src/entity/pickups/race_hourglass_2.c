#include "entity.h"
#include "race_hourglass_states.h"
#include "struct_copies.h"

/* 0x800E73BC */
void UpdateRaceHourglass(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_raceHourglassStates[self->state](self);
}
