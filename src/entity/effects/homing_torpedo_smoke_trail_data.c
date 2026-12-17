#include "state_tables.h"
#include "torpedo_smoke_trail.h"
#include "effect_functions.h"
#include "entity_callback_tables.h"
#include "scalar_types.h"

void HomingTorpedoSmokeTrail_StartEmitting(Model *self);
void HomingTorpedoSmokeTrail_EmitPuffs(Model *self);
void HomingTorpedoSmokeTrail_RemoveWhenDone(Model *self);

/* 0x80103AEC */
ModelFunc g_homingTorpedoSmokeTrailSteps[] = {
    HomingTorpedoSmokeTrail_StartEmitting,
    HomingTorpedoSmokeTrail_EmitPuffs,
    HomingTorpedoSmokeTrail_RemoveWhenDone,
};

void HomingTorpedoSmokeTrail_Init(Model *self);
void HomingTorpedoSmokeTrail_DrawPuffs(Model *self);

/* 0x80103AE4 */
ModelFunc g_homingTorpedoSmokeTrailStates[] = {
    HomingTorpedoSmokeTrail_Init,
    HomingTorpedoSmokeTrail_DrawPuffs,
};

/* 0x80103AF8 */
uint8_t g_homingTorpedoSmokeTrailFrameColumns[8] = {
    144, 96, 48, 0, 144, 96, 48, 0,
};

/* 0x80103B00 */
uint8_t g_homingTorpedoSmokeTrailFrameRows[8] = {
    48, 48, 48, 48, 0, 0, 0, 0,
};
