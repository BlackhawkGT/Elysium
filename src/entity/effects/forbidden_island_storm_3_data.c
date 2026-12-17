#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F1494 in DAT/ST02T.BIN */
uint8_t g_forbiddenIslandStormTwoStripBackdropRows[8] = {
    0, 16, 32, 48, 64, 64, 64, 64,
};

/* 0x800F149C in DAT/ST02T.BIN */
uint8_t g_forbiddenIslandStormDriftingBackdropRows[4] = {
    0,
    16,
    32,
    48,
};

/* 0x800F14A0 in DAT/ST02T.BIN */
uint8_t g_forbiddenIslandStormTallBackdropRows[12] = {
    0, 16, 32, 48, 64, 64, 64, 64, 64, 64, 64, 64,
};

/* 0x800F14AC in DAT/ST02T.BIN */
int16_t g_forbiddenIslandStormQuadCorners[4][4] = {
    { 129, -256, 512, 0 },
    { -128, -256, 512, 0 },
    { 128, -96, 512, 0 },
    { -128, -96, 512, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_forbidden_island_storm_3_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormDriftingBackdropRows, sizeof(g_forbiddenIslandStormDriftingBackdropRows)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormQuadCorners, sizeof(g_forbiddenIslandStormQuadCorners)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormTallBackdropRows, sizeof(g_forbiddenIslandStormTallBackdropRows)},
    {"DAT/ST02T.BIN", (void *)&g_forbiddenIslandStormTwoStripBackdropRows, sizeof(g_forbiddenIslandStormTwoStripBackdropRows)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormDriftingBackdropRows, sizeof(g_forbiddenIslandStormDriftingBackdropRows)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormQuadCorners, sizeof(g_forbiddenIslandStormQuadCorners)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormTallBackdropRows, sizeof(g_forbiddenIslandStormTallBackdropRows)},
    {"DAT/ST3AT.BIN", (void *)&g_forbiddenIslandStormTwoStripBackdropRows, sizeof(g_forbiddenIslandStormTwoStripBackdropRows)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormDriftingBackdropRows, sizeof(g_forbiddenIslandStormDriftingBackdropRows)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormQuadCorners, sizeof(g_forbiddenIslandStormQuadCorners)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormTallBackdropRows, sizeof(g_forbiddenIslandStormTallBackdropRows)},
    {"DAT/ST49T.BIN", (void *)&g_forbiddenIslandStormTwoStripBackdropRows, sizeof(g_forbiddenIslandStormTwoStripBackdropRows)},
    {0},
};
