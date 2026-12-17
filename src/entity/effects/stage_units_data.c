#include "falling_debris.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FE4E8 in DAT/ST40T.BIN */
uint8_t g_elysiumLightEffectFaces[4][4] = {
    { 0, 1, 7, 8 },
    { 2, 3, 1, 8 },
    { 4, 5, 3, 8 },
    { 6, 7, 5, 8 },
};

/* 0x800FED7C */
FallingDebrisUV g_fallingDebrisUVs[4] = {
    { 136, 96, 31, 31 },
    { 128, 96, 63, 63 },
    { 192, 64, 31, 32 },
    { 192, 64, 63, 63 },
};

/* 0x8010820C in DAT/ST12T.BIN */
signed char g_mandaRuinsRibbonSwaySteps[32] = {
    1, 2, 3, 4, 4, 4, 4, 4, 3, 3, 2, 2, 1, 0, 1, 2, 3, 3, 4, 4, 4, 4, 8, 4, 4, 4, 3, 2, 1, 2, 3, 4,
};

/* 0x800FECFC */
SVECTOR g_fallingDebrisQuads[4][4] = {
    { { -64, -32, 0, 0 }, { 64, -32, 0, 0 }, { -64, 32, 0, 0 }, { 64, 32, 0, 0 } },
    { { -128, -64, 0, 0 }, { 128, -64, 0, 0 }, { -128, 64, 0, 0 }, { 128, 64, 0, 0 } },
    { { -256, -128, 0, 0 }, { 256, -128, 0, 0 }, { -256, 128, 0, 0 }, { 256, 128, 0, 0 } },
    { { -256, -256, 0, 0 }, { 256, -256, 0, 0 }, { -256, 256, 0, 0 }, { 256, 256, 0, 0 } },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_stage_units_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRibbonSwaySteps, sizeof(g_mandaRuinsRibbonSwaySteps)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRibbonSwaySteps, sizeof(g_mandaRuinsRibbonSwaySteps)},
    {"DAT/ST3BT.BIN", (void *)&g_fallingDebrisQuads, sizeof(g_fallingDebrisQuads)},
    {"DAT/ST3BT.BIN", (void *)&g_fallingDebrisUVs, sizeof(g_fallingDebrisUVs)},
    {"DAT/ST40T.BIN", (void *)&g_elysiumLightEffectFaces, sizeof(g_elysiumLightEffectFaces)},
    {"DAT/ST4CT.BIN", (void *)&g_elysiumLightEffectFaces, sizeof(g_elysiumLightEffectFaces)},
    {0},
};
