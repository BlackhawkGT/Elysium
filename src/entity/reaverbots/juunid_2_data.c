#include "collision_shape.h"
#include "state_tables.h"

/* 0x800FB84C in DAT/ST36T.BIN */
CollisionShape g_juunidCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_juunid_2_data[] = {
    {"DAT/ST36T.BIN", (void *)&g_juunidCollisionShape, sizeof(g_juunidCollisionShape)},
    {"DAT/ST37T.BIN", (void *)&g_juunidCollisionShape, sizeof(g_juunidCollisionShape)},
    {"DAT/ST38T.BIN", (void *)&g_juunidCollisionShape, sizeof(g_juunidCollisionShape)},
    {"DAT/ST4DT.BIN", (void *)&g_juunidCollisionShape, sizeof(g_juunidCollisionShape)},
    {"DAT/ST50T.BIN", (void *)&g_juunidCollisionShape, sizeof(g_juunidCollisionShape)},
    {0},
};
