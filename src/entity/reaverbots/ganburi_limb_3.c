#include "entity.h"
#include "flag_names.h"
#include "ganburi_limb_callbacks.h"
#include "models_props.h"
#include "struct_copies.h"

/* 0x800F260C */
void UpdateGanburiLimb(Model *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_ganburiLimbStates[self->state](self);
    GanburiLimb_AnimateEffect(self, GANBURI_LIMB_DATA(self));
    SetGanburiLimbHitSphere(self);
}
