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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_flame_trail_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_flameTrailDustFrames, sizeof(g_flameTrailDustFrames)},
    {"DAT/ST27T.BIN", (void *)&g_flameTrailStates, sizeof(g_flameTrailStates)},
    {"DAT/ST28T.BIN", (void *)&g_flameTrailDustFrames, sizeof(g_flameTrailDustFrames)},
    {"DAT/ST28T.BIN", (void *)&g_flameTrailStates, sizeof(g_flameTrailStates)},
    {"DAT/ST3302T.BIN", (void *)&g_flameTrailDustFrames, sizeof(g_flameTrailDustFrames)},
    {"DAT/ST3302T.BIN", (void *)&g_flameTrailStates, sizeof(g_flameTrailStates)},
    {"DAT/ST33T.BIN", (void *)&g_flameTrailDustFrames, sizeof(g_flameTrailDustFrames)},
    {"DAT/ST33T.BIN", (void *)&g_flameTrailStates, sizeof(g_flameTrailStates)},
    {"DAT/ST34T.BIN", (void *)&g_flameTrailDustFrames, sizeof(g_flameTrailDustFrames)},
    {"DAT/ST34T.BIN", (void *)&g_flameTrailStates, sizeof(g_flameTrailStates)},
    {"DAT/ST45T.BIN", (void *)&g_flameTrailDustFrames, sizeof(g_flameTrailDustFrames)},
    {"DAT/ST45T.BIN", (void *)&g_flameTrailStates, sizeof(g_flameTrailStates)},
    {0},
};
