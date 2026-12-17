#include "scene_data.h"
#include "state_tables.h"

/* 0x800E72E0 */
TransitionSpot g_forbiddenIslandEvent29ReturnSpot = { { 1755, -594, 4702, 1894 } };

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_forbidden_island_event_29_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent29ReturnSpot, sizeof(g_forbiddenIslandEvent29ReturnSpot)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent29ReturnSpot, sizeof(g_forbiddenIslandEvent29ReturnSpot)},
    {0},
};
