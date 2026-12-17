#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F9F48 */
CollisionShape g_icefieldDropshipCollisionShape = {
    -128, 128, -128, 0, -128, 128,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_icefield_dropship_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_icefieldDropshipCollisionShape, sizeof(g_icefieldDropshipCollisionShape)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldDropshipCollisionShape, sizeof(g_icefieldDropshipCollisionShape)},
    {0},
};
