#include "collision_shape.h"
#include "state_tables.h"

/* 0x800F9F6C in DAT/ST1001T.BIN */
CollisionShape g_snowlbitShotCollisionShape = { -96, 96, -64, 0, -96, 96 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_effects_snowlbit_shot_3_data[] = {
    {"DAT/ST1001T.BIN", (void *)&g_snowlbitShotCollisionShape, sizeof(g_snowlbitShotCollisionShape)},
    {"DAT/ST10T.BIN", (void *)&g_snowlbitShotCollisionShape, sizeof(g_snowlbitShotCollisionShape)},
    {"DAT/ST1101T.BIN", (void *)&g_snowlbitShotCollisionShape, sizeof(g_snowlbitShotCollisionShape)},
    {"DAT/ST11T.BIN", (void *)&g_snowlbitShotCollisionShape, sizeof(g_snowlbitShotCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_snowlbitShotCollisionShape, sizeof(g_snowlbitShotCollisionShape)},
    {0},
};
