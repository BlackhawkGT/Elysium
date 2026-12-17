#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F686C in DAT/ST3302T.BIN */
uint8_t g_wojigaironShotStatsRows[4] = {
    0,
    0,
    1,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_wojigairon_7_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironShotStatsRows, sizeof(g_wojigaironShotStatsRows)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironShotStatsRows, sizeof(g_wojigaironShotStatsRows)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironShotStatsRows, sizeof(g_wojigaironShotStatsRows)},
    {0},
};
