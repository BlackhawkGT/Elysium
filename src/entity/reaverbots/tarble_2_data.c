#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80107AE8 in DAT/ST12T.BIN */
CollisionCylinder g_tarbleExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x80105078 */
uint8_t g_unusedTarbleBytes[32] = {
    64, 48, 96, 48, 96, 48, 64, 48, 64, 48, 96, 48, 96, 48, 64, 48,
    0,  32, 0,  32, 96, 32, 64, 32, 32, 48, 32, 48, 32, 0,  32, 0,
};
