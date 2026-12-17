#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800E9C64 in DAT/ST59T.BIN */
uint8_t g_raceCourseEntityCounts[4] = {
    3,
    5,
    7,
    0,
};

/* 0x800E9C68 in DAT/ST59T.BIN */
/* Eight spawn records for each of the 3 courses. */
EntitySpawn g_raceCourseEntities[3][8] = {
    {
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, 7296, -553, 6707, 0 },
        { ENTITY_ACTIVE, 1, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, 8516, -825, 3038, 0 },
        { ENTITY_ACTIVE, 2, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, 708, -597, 7010, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    },
    {
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, 10378, -857, 2573, 0 },
        { ENTITY_ACTIVE, 1, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -3869, -1603, 9498, 0 },
        { ENTITY_ACTIVE, 2, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -10033, -559, 4680, 0 },
        { ENTITY_ACTIVE, 3, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -10069, -821, -4836, 0 },
        { ENTITY_ACTIVE, 4, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -6392, -1350, -10506, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    },
    {
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, 9519, -597, -3265, 0 },
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -1237, -474, 12060, 0 },
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -10321, -624, 9641, 0 },
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, 1199, -1219, -10219, 0 },
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, 3291, -423, 11641, 0 },
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -10956, -1034, -689, 0 },
        { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0A, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -6333, -967, -9433, 0 },
        { 0, 0, SPAWN_PLAYER, 0x00, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_race_course_menu_data[] = {
    {"DAT/ST59T.BIN", (void *)&g_raceCourseEntities, sizeof(g_raceCourseEntities)},
    {"DAT/ST59T.BIN", (void *)&g_raceCourseEntityCounts, sizeof(g_raceCourseEntityCounts)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseEntities, sizeof(g_raceCourseEntities)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseEntityCounts, sizeof(g_raceCourseEntityCounts)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseEntities, sizeof(g_raceCourseEntities)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseEntityCounts, sizeof(g_raceCourseEntityCounts)},
    {0},
};
