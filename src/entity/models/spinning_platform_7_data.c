#include "collision_shape.h"
#include "state_tables.h"

/* 0x80107EC8 in DAT/ST12T.BIN */
CollisionShape g_spinningPlatformCollisionShape = { -64, 64, -64, 0, -64, 64 };

/* 0x80107ED4 in DAT/ST12T.BIN */
CollisionCylinder g_spinningPlatformExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -32, 32 },
};
