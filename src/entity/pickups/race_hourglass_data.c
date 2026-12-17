#include "collision_shape.h"
#include "state_tables.h"

/* 0x800E9B30 in DAT/ST59T.BIN */
CollisionShape g_raceHourglassCollisionShape = { -48, 48, -48, 48, -48, 48 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_race_hourglass_data[] = {
    {"DAT/ST59T.BIN", (void *)&g_raceHourglassCollisionShape, sizeof(g_raceHourglassCollisionShape)},
    {"DAT/ST5AT.BIN", (void *)&g_raceHourglassCollisionShape, sizeof(g_raceHourglassCollisionShape)},
    {"DAT/ST5BT.BIN", (void *)&g_raceHourglassCollisionShape, sizeof(g_raceHourglassCollisionShape)},
    {0},
};
