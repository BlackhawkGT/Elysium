#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FFD24 */
CollisionShape g_glydeDracheAceRuminoaCityCollisionShape[2] = {
    { -128, 128, -240, 240, -250, 250 },
    { -64, 64, -64, 64, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_defense_platform_data[] = {
    {"DAT/ST1902T.BIN", (void *)&g_glydeDracheAceRuminoaCityCollisionShape, sizeof(g_glydeDracheAceRuminoaCityCollisionShape)},
    {"DAT/ST19T.BIN", (void *)&g_glydeDracheAceRuminoaCityCollisionShape, sizeof(g_glydeDracheAceRuminoaCityCollisionShape)},
    {0},
};
