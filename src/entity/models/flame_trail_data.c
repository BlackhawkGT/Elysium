#include "game_functions.h"
#include "state_tables.h"
#include "scalar_types.h"

void FlameTrail_Reset(Model *self);
void FlameTrail_Update(Model *self);

/* 0x800F261C */
ModelFunc g_flameTrailStates[] = {
    FlameTrail_Reset,
    FlameTrail_Update,
    RemoveModelState,
};

/* 0x80100E98 in DAT/ST27T.BIN */
uint8_t g_flameTrailDustFrames[8] = {
    0, 48, 96, 144, 0, 48, 96, 144,
};
