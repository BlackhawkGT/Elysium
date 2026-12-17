#include "ground_shockwave.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void GroundShockwave_Init(Model *self, GroundShockwaveWork *data);
void GroundShockwave_ExpandAndHit(Model *self, GroundShockwaveWork *data);

/* 0x80101088 in DAT/ST0FT.BIN */
GroundShockwaveStateFunc g_groundShockwaveStates[] = {
    GroundShockwave_Init,
    GroundShockwave_ExpandAndHit,
};

/* 0x80101070 in DAT/ST0FT.BIN */
GroundShockwaveTexture g_groundShockwaveTextures[3] = {
    { 0x2E, 0x7C10, 256, 22 },
    { 0x2E, 0x7DD1, 64, 12 },
    { 0x2E, 0x7DD1, 256, 22 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_ground_shockwave_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_groundShockwaveStates, sizeof(g_groundShockwaveStates)},
    {"DAT/ST0FT.BIN", (void *)&g_groundShockwaveTextures, sizeof(g_groundShockwaveTextures)},
    {"DAT/ST14T.BIN", (void *)&g_groundShockwaveStates, sizeof(g_groundShockwaveStates)},
    {"DAT/ST14T.BIN", (void *)&g_groundShockwaveTextures, sizeof(g_groundShockwaveTextures)},
    {"DAT/ST28T.BIN", (void *)&g_groundShockwaveStates, sizeof(g_groundShockwaveStates)},
    {"DAT/ST28T.BIN", (void *)&g_groundShockwaveTextures, sizeof(g_groundShockwaveTextures)},
    {"DAT/ST2FT.BIN", (void *)&g_groundShockwaveStates, sizeof(g_groundShockwaveStates)},
    {"DAT/ST2FT.BIN", (void *)&g_groundShockwaveTextures, sizeof(g_groundShockwaveTextures)},
    {"DAT/ST3BT.BIN", (void *)&g_groundShockwaveStates, sizeof(g_groundShockwaveStates)},
    {"DAT/ST3BT.BIN", (void *)&g_groundShockwaveTextures, sizeof(g_groundShockwaveTextures)},
    {"DAT/ST4BT.BIN", (void *)&g_groundShockwaveStates, sizeof(g_groundShockwaveStates)},
    {"DAT/ST4BT.BIN", (void *)&g_groundShockwaveTextures, sizeof(g_groundShockwaveTextures)},
    {"DAT/ST4CT.BIN", (void *)&g_groundShockwaveStates, sizeof(g_groundShockwaveStates)},
    {"DAT/ST4CT.BIN", (void *)&g_groundShockwaveTextures, sizeof(g_groundShockwaveTextures)},
    {0},
};
