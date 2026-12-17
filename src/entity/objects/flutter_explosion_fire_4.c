#include "struct_copies.h"

extern void (*g_flutterExplosionFireStates[])(Model *self);

/* 0x800EA994 */
void UpdateFlutterExplosionFire(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_flutterExplosionFireStates[self->state](self);
}
