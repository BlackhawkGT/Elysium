#include "collision_shape.h"
#include "state_tables.h"

/* 0x80107EC8 in DAT/ST12T.BIN */
CollisionShape g_spinningPlatformCollisionShape = { -64, 64, -64, 0, -64, 64 };

/* 0x80107ED4 in DAT/ST12T.BIN */
CollisionCylinder g_spinningPlatformExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -32, 32 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_models_spinning_platform_7_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformCollisionShape, sizeof(g_spinningPlatformCollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_spinningPlatformExtraCollisionShapes, sizeof(g_spinningPlatformExtraCollisionShapes)},
    {"DAT/ST13T.BIN", (void *)&g_spinningPlatformCollisionShape, sizeof(g_spinningPlatformCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_spinningPlatformExtraCollisionShapes, sizeof(g_spinningPlatformExtraCollisionShapes)},
    {0},
};
