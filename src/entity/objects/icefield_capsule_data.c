#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FA040 */
CollisionShape g_icefieldCapsuleCollisionShape = { -128, 128, -128, 0, -128, 128 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_icefield_capsule_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_icefieldCapsuleCollisionShape, sizeof(g_icefieldCapsuleCollisionShape)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldCapsuleCollisionShape, sizeof(g_icefieldCapsuleCollisionShape)},
    {0},
};
