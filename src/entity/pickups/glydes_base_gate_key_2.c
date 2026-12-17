#include "entity.h"
#include "struct_copies.h"

extern void (*g_glydesBaseGateKeyStates[])(Model *self);

/* 0x800FA1C8 */
void UpdateGlydesBaseGateKey(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydesBaseGateKeyStates[self->state](self);
}
