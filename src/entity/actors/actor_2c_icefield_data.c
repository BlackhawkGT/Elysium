#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F9F30 in DAT/ST1001T.BIN */
CollisionShape g_actor2CCollisionShape = { -256, 256, -640, 0, -256, 256 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_actors_actor_2c_icefield_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_actor2CCollisionShape, sizeof(g_actor2CCollisionShape)},
    {"DAT/ST10T.BIN", (void *)&g_actor2CCollisionShape, sizeof(g_actor2CCollisionShape)},
    {"DAT/ST49T.BIN", (void *)&g_actor2CCollisionShape, sizeof(g_actor2CCollisionShape)},
    {0},
};
