#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FEAA4 in DAT/ST2DT.BIN */
CollisionShape g_ruinsBoulderCollisionShape = { -32, 32, -64, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_ruins_boulder_3_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_ruinsBoulderCollisionShape, sizeof(g_ruinsBoulderCollisionShape)},
    {"DAT/ST2ET.BIN", (void *)&g_ruinsBoulderCollisionShape, sizeof(g_ruinsBoulderCollisionShape)},
    {0},
};
