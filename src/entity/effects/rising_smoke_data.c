#include "effect_functions.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void RisingSmoke_Init(Model *self);
void RisingSmoke_AnimatePuffs(Model *self);

/* 0x800EF7F0 in DAT/ST00T.BIN; 50 other stage files have a copy. */
ModelFunc g_risingSmokeStates[] = {
    RisingSmoke_Init,
    RisingSmoke_AnimatePuffs,
};

void HomingTorpedoSmokeTrail_StartEmitting(Model *self);
void RisingSmoke_UpdateTrailPoints(Model *self);
void RisingSmoke_RemoveWhenDone(Model *self);

/* 0x800EF7F8 in DAT/ST00T.BIN */
ModelFunc g_risingSmokeSteps[] = {
    HomingTorpedoSmokeTrail_StartEmitting,
    RisingSmoke_UpdateTrailPoints,
    RisingSmoke_RemoveWhenDone,
};

/* 0x800EF804 in DAT/ST00T.BIN */
uint8_t g_risingSmokeFrames[8] = {
    0, 48, 96, 144, 0, 48, 96, 144,
};
