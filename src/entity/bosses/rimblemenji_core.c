#include "entity.h"
#include "game_functions.h"

/* 0x800FAA38 */
void RimblemenjiCore_Init(Model *self)
{
    if (AttachEntityModelVariant(self, &self->statsRow) == 0) {
        RemoveModel(self);
        return;
    }
    self->state = 1;
}

#include "angles.h"
#include "flag_names.h"
#include "models_misc.h"
#include "struct_copies.h"
#include "effect_functions.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "entity_dispatch.h"

/* 0x800FAA7C */
void RimblemenjiCore_TurnTowardTarget(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint16_t current, target;
    int16_t delta;
    EffectModelData *data = EFFECT_MODEL_DATA(self);

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        self->tint = (uint32_t)(signed char)self->spawn.settings.spawnSetting |
                     ((uint32_t)(signed char)self->spawn.settings.spawnSetting2 << 5) |
                     ((uint32_t)(signed char)self->spawn.settings.spawnSetting3 << 10);
    } else {
        self->spawn.settings.spawnSetting4 = 0;
        self->tint = ENTITY_TINT_FLASH;
    }
    current = (uint16_t)self->rotation.heading;
    target = (uint16_t)data->extra.rimblemenjiCore.targetX;
    delta = current - target;
    if (delta >= 2048)
        delta -= 4096;
    if (delta < -2048)
        delta += 4096;
    if (delta >= 64)
        self->rotation.heading = current - 64;
    else if (delta <= -64)
        self->rotation.heading = current + 64;
    else
        self->rotation.heading = target;
    if (self->rotation.heading >= ANGLE_180)
        self->rotation.heading -= ANGLE_360;
    if (self->rotation.heading < -ANGLE_180)
        self->rotation.heading += ANGLE_360;
    current = (uint16_t)self->rotation.pitch;
    target = (uint16_t)data->extra.rimblemenjiCore.targetY;
    delta = current - target;
    if (delta >= 2048)
        delta -= 4096;
    if (delta < -2048)
        delta += 4096;
    if (delta >= 64)
        self->rotation.pitch = current - 64;
    else if (delta <= -64)
        self->rotation.pitch = current + 64;
    else
        self->rotation.pitch = target;
    if (self->rotation.pitch >= ANGLE_180)
        self->rotation.pitch -= ANGLE_360;
    if (self->rotation.pitch < -ANGLE_180)
        self->rotation.pitch += ANGLE_360;
}

extern ModelFunc g_rimblemenjiCoreStates[];

/* 0x800FA9FC */
void UpdateRimblemenjiCore(Model *self)
{
    ENTITY_HANDLER(self, g_rimblemenjiCoreStates, state)(self);
}
