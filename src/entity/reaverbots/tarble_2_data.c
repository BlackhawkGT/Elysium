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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_tarble_2_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_tarbleExtraCollisionShapes, sizeof(g_tarbleExtraCollisionShapes)},
    {"DAT/ST12T.BIN", (void *)&g_unusedTarbleBytes, sizeof(g_unusedTarbleBytes)},
    {"DAT/ST13T.BIN", (void *)&g_tarbleExtraCollisionShapes, sizeof(g_tarbleExtraCollisionShapes)},
    {"DAT/ST13T.BIN", (void *)&g_unusedTarbleBytes, sizeof(g_unusedTarbleBytes)},
    {"DAT/ST14T.BIN", (void *)&g_tarbleExtraCollisionShapes, sizeof(g_tarbleExtraCollisionShapes)},
    {"DAT/ST14T.BIN", (void *)&g_unusedTarbleBytes, sizeof(g_unusedTarbleBytes)},
    {0},
};
