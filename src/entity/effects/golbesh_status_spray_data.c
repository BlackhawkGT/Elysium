#include "collision_shape.h"
#include "state_tables.h"

/* 0x801081BC in DAT/ST12T.BIN */
struct CollisionShape g_golbeshStatusSprayCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_golbesh_status_spray_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_golbeshStatusSprayCollisionShape, sizeof(g_golbeshStatusSprayCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_golbeshStatusSprayCollisionShape, sizeof(g_golbeshStatusSprayCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_golbeshStatusSprayCollisionShape, sizeof(g_golbeshStatusSprayCollisionShape)},
    {"DAT/ST4DT.BIN", (void *)&g_golbeshStatusSprayCollisionShape, sizeof(g_golbeshStatusSprayCollisionShape)},
    {"DAT/ST55T.BIN", (void *)&g_golbeshStatusSprayCollisionShape, sizeof(g_golbeshStatusSprayCollisionShape)},
    {0},
};
