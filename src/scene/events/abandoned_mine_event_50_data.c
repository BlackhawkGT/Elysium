#include "scalar_types.h"
#include "state_tables.h"

/* 0x801016B0 */
uint32_t g_abandonedMineEvent50CueStart = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_abandoned_mine_event_50_data[] = {
    {"DAT/ST0FT.BIN", &g_abandonedMineEvent50CueStart, sizeof(g_abandonedMineEvent50CueStart)},
    {0},
};
