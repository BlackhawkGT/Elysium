#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F67A0 in DAT/ST3302T.BIN */
uint8_t g_wojigaironLaunchHomingOrbsStatsRows[4] = {
    0,
    0,
    1,
    0,
};

/* 0x800F67FC in DAT/ST3302T.BIN */
uint8_t g_wojigaironSprayFlameAtPlayerStatsRows[4] = {
    0,
    0,
    1,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_wojigairon_3_data[] = {
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironLaunchHomingOrbsStatsRows, sizeof(g_wojigaironLaunchHomingOrbsStatsRows)},
    {"DAT/ST3302T.BIN", (void *)&g_wojigaironSprayFlameAtPlayerStatsRows, sizeof(g_wojigaironSprayFlameAtPlayerStatsRows)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironLaunchHomingOrbsStatsRows, sizeof(g_wojigaironLaunchHomingOrbsStatsRows)},
    {"DAT/ST33T.BIN", (void *)&g_wojigaironSprayFlameAtPlayerStatsRows, sizeof(g_wojigaironSprayFlameAtPlayerStatsRows)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironLaunchHomingOrbsStatsRows, sizeof(g_wojigaironLaunchHomingOrbsStatsRows)},
    {"DAT/ST45T.BIN", (void *)&g_wojigaironSprayFlameAtPlayerStatsRows, sizeof(g_wojigaironSprayFlameAtPlayerStatsRows)},
    {0},
};
