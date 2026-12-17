#include "scalar_types.h"
#include "state_tables.h"

/* 0x80100D4C */
CollisionShape g_blitzkriegLandingCollisionShape = { -255, 255, -315, -155, -255, 255 };

/* 0x80100D58 */
int16_t g_unusedBlitzkriegLandingData[6] = {
    0, 0, 0, -3072, 0, 0,
};

/* 0x80100DB4 */
uint32_t g_blitzkriegSpotDistances[2] = {
    40544,
    30765,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_blitzkrieg_12_data[] = {
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegLandingCollisionShape, sizeof(g_blitzkriegLandingCollisionShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_blitzkriegSpotDistances, sizeof(g_blitzkriegSpotDistances)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegLandingCollisionShape, sizeof(g_blitzkriegLandingCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_blitzkriegSpotDistances, sizeof(g_blitzkriegSpotDistances)},
    {0},
};
