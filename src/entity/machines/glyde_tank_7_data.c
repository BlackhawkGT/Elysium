#include "scalar_types.h"
#include "state_tables.h"

/* 0x8010345C in DAT/ST1F01T.BIN */
CollisionShape g_glydeTankCollisionShape[2] = {
    { -192, 192, -128, -16, -192, 192 },
    { -64, 64, -64, 64, -64, 64 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_tank_7_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_glydeTankCollisionShape, sizeof(g_glydeTankCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_glydeTankCollisionShape, sizeof(g_glydeTankCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_glydeTankCollisionShape, sizeof(g_glydeTankCollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeTankCollisionShape, sizeof(g_glydeTankCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_glydeTankCollisionShape, sizeof(g_glydeTankCollisionShape)},
    {0},
};
