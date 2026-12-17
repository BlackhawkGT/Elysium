#include "scalar_types.h"
#include "state_tables.h"

/* 0x800EF3CC */
int16_t g_stage53Event62SmokeSpots[3][4] = {
    { -64, -72, 0, 0 },
    { 0, -448, 1344, 0 },
    { -384, -512, 320, 0 },
};

/* 0x800EF3E4 */
int16_t g_stage53Event62BurstSpot1[4] = { -6952, -1152, -760, 0 };

/* 0x800EF3EC */
int16_t g_stage53Event62BurstSpot2[4] = { -6952, -1152, -660, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_53_event_62_data[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62BurstSpot1, sizeof(g_stage53Event62BurstSpot1)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62BurstSpot2, sizeof(g_stage53Event62BurstSpot2)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62SmokeSpots, sizeof(g_stage53Event62SmokeSpots)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62BurstSpot1, sizeof(g_stage53Event62BurstSpot1)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62BurstSpot2, sizeof(g_stage53Event62BurstSpot2)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62SmokeSpots, sizeof(g_stage53Event62SmokeSpots)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62BurstSpot1, sizeof(g_stage53Event62BurstSpot1)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62BurstSpot2, sizeof(g_stage53Event62BurstSpot2)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62SmokeSpots, sizeof(g_stage53Event62SmokeSpots)},
    {0},
};
