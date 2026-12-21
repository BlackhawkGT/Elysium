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
