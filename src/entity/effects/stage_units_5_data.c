#include "snowstorm_overlay.h"
#include "state_tables.h"

/* 0x800F1518 in DAT/ST02T.BIN */
SnowstormOverlayWave g_snowstormOverlayWaves[2] = {
    { 48, 16, 320, -240 },
    { 16, 0, -8, 8 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_stage_units_5_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST03T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST1001T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST10T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST1101T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST11T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST1D01T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST1DT.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {"DAT/ST49T.BIN", (void *)&g_snowstormOverlayWaves, sizeof(g_snowstormOverlayWaves)},
    {0},
};
