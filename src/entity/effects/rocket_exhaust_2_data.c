#include "handler_tables.h"
#include "state_tables.h"

void RocketExhaust_Init(Model *self);
void RocketExhaust_DrawPuffs(Model *self);

/* 0x800F228C */
ModelFunc g_rocketExhaustStates[] = {
    RocketExhaust_Init,
    RocketExhaust_DrawPuffs,
};

void HomingTorpedoSmokeTrail_StartEmitting(Model *self);
void RocketExhaust_EmitPuffs(Model *self);
void RisingSmoke_RemoveWhenDone(Model *self);

/* 0x800F2294 */
ModelFunc g_rocketExhaustSteps[3] = {
    HomingTorpedoSmokeTrail_StartEmitting,
    RocketExhaust_EmitPuffs,
    RisingSmoke_RemoveWhenDone,
};

/* Nothing reads this color word. */
/* 0x800F22A0 */
uint32_t g_rocketExhaustUnusedColor = 0x80804000;

/* 0x800F22A4 */
/* Brightness of a flame puff for each 8-tick frame of its age. */
uint8_t g_rocketExhaustBrightnessSteps[28] = {
    32, 48, 64, 80, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 96, 0,
};
