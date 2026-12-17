#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80107EFC */
CollisionShape g_spinningPlatformVariant2CollisionShape = { -128, 128, -128, 0, -128, 128 };

/* 0x80107F08 */
/* x, y, z and heading of each corner, like g_spinningPlatformAnchors. Nothing reads them. */
int16_t g_spinningPlatformVariant2CornerSpots[4][4] = {
    { 896, 0, 384, 1024 },
    { -896, 0, 384, 0 },
    { -896, 0, -1408, 3072 },
    { 896, 0, -1408, 2048 },
};

/* 0x80107F30 */
uint8_t g_spinningPlatformVariant2Models[4] = { 1, 1, 1, 1 };
