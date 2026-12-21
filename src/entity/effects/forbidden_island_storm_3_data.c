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
