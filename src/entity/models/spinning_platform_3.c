#include "entity.h"
#include "struct_copies.h"

extern void (*g_spinningPlatformVariant1States[])(Model *self);

/* 0x800FAE90 */
void UpdateSpinningPlatform_Variant1(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_spinningPlatformVariant1States[self->state](self);
}

extern void (*g_spinningPlatformVariant2States[])(Model *self);

/* 0x800FABF0 */
void UpdateSpinningPlatform_Variant2(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_spinningPlatformVariant2States[self->state](self);
}
