#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "models_props.h"
#include "spinning_platform.h"
#include "struct_copies.h"
void SpinningPlatform_Variant1_MoveToCenterThenPause();


/* 0x800FB2AC */
void SpinningPlatform_Variant1_SetNearTarget(Model *self)
{
    uint8_t *step = &self->step;
    SpinningPlatformAnchor *anchor;
    LongVector rotationOutput;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    anchor = &g_spinningPlatformAnchors[(signed char)self->spawn.settings.spawnSetting];
    RotateVectorY(&rotationOutput, anchor->heading, -5376, 0, -8192);
    data->modeData.target.targetX = (short)(rotationOutput.x >> 16) + anchor->x;
    data->modeData.target.targetZ = (short)(rotationOutput.z >> 16) + anchor->z;
    *step = 3;
    ENTITY_RESET_PHASE(self);
    SpinningPlatform_Variant1_MoveToCenterThenPause(self);
}

/* 0x800FB424 */
void SpinningPlatform_Variant1_SetFarTarget(Model *self)
{
    uint8_t *step = &self->step;
    SpinningPlatformAnchor *anchor;
    LongVector rotationOutput;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    SpinningPlatformData *data = SPINNING_PLATFORM_DATA(self);
    anchor = &g_spinningPlatformAnchors[(signed char)self->spawn.settings.spawnSetting];
    RotateVectorY(&rotationOutput, anchor->heading, -5376, 0, -20480);
    data->modeData.target.targetX = (short)(rotationOutput.x >> 16) + anchor->x;
    data->modeData.target.targetZ = (short)(rotationOutput.z >> 16) + anchor->z;
    *step = 5;
    ENTITY_RESET_PHASE(self);
    SpinningPlatform_Variant1_MoveToCenterThenPause(self);
}
