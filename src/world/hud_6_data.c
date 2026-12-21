#include "gauges.h"

/* 0x800E0968 */
Gauge g_gauges[GAUGE_COUNT] = { 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_world_hud_6_data[] = {
    {"COMMON/GAME.BIN", &g_gauges, sizeof(g_gauges)},
    {0},
};
