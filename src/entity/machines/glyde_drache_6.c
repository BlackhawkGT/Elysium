#include "glyde_drache_scene_steps.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "glyde_drache_steps.h"
#include "player.h"
#include "struct_copies.h"
#include "flag_names.h"
#include "glyde_drache_nino_roof_variant2.h"

/* 0x800F5828 */
void GlydeDrache_DefensePlatform_Variant1_RunStep(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    g_glydeDracheDefensePlatformVariant1Steps[self->step](self);
    if ((data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) != 0) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self) != 0) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    GlydeDrache_TurnTowardHeading(self);
}

/* 0x800ED724 */
void GlydeDracheAce_RuminoaCity_RunStep(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    g_glydeDracheAceRuminoaCitySteps[self->step](self);
    if ((data->moveFlags & GLYDE_DRACHE_PENDULUM_SWING) != 0) {
        data->status |= GLYDE_DRACHE_NO_BANKING;
        if (UpdatePendulumSwing(self) != 0) {
            data->moveFlags &= ~GLYDE_DRACHE_PENDULUM_SWING;
            data->status &= ~GLYDE_DRACHE_NO_BANKING;
        }
    }
    if ((data->status & GLYDE_DRACHE_ROTATE_AROUND_PIVOT) != 0) {
        RotateAroundPivot(self);
    }
    BankModelIntoTurn(self);
}

extern ModelFunc g_glydeDracheAceRuminoaCityStates[4];

/* 0x800ED56C */
void UpdateGlydeDracheAce_RuminoaCity(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned flags;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeDracheAceRuminoaCityStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        flags = data->status;
        if ((flags & 1) != 0) {
            GlydeDrache_FireShot(self, 0, 96);
        }
        if ((flags & 2) != 0) {
            GlydeDrache_FireShot(self, 1, 96);
        }
        data->status &= ~3;
    }
}

/* 0x800F38A4 */
void UpdateGlydeDrache_NinoRoof_Variant2(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeDracheNinoRoofVariant2States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        data->status &= ~3;
    }
}

extern ModelFunc g_glydeDracheDefensePlatformVariant1States[];

/* 0x800F5684 */
void UpdateGlydeDrache_DefensePlatform_Variant1(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    unsigned flags;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeDracheDefensePlatformVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        flags = data->status;
        if ((flags & 1) != 0) {
            GlydeDrache_FireShot(self, 0, 96);
        }
        if ((flags & 2) != 0) {
            GlydeDrache_FireShot(self, 1, 96);
        }
        data->status &= ~3;
    }
}
