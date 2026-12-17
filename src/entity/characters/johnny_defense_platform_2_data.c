#include "scalar_types.h"
#include "state_tables.h"

/* 0x80104C28 in DAT/ST15T.BIN */
CollisionCylinder g_johnnyDefensePlatformExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_johnny_defense_platform_2_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_johnnyDefensePlatformExtraCollisionShapes, sizeof(g_johnnyDefensePlatformExtraCollisionShapes)},
    {"DAT/ST16T.BIN", (void *)&g_johnnyDefensePlatformExtraCollisionShapes, sizeof(g_johnnyDefensePlatformExtraCollisionShapes)},
    {0},
};
