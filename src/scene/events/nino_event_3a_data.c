#include "scalar_types.h"
#include "state_tables.h"

/* 0x80108440 */
int16_t g_ninoEvent3AStreakStarts[3][4] = {
    { -134, -228, 277, 0 },
    { -134, -228, 226, 0 },
    { -134, -228, 180, 0 },
};

/* 0x80108458 */
int16_t g_ninoEvent3AStreakEnds[3][4] = {
    { -801, -358, 277, 0 },
    { -801, -358, 226, 0 },
    { -801, -358, 180, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3a_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3AStreakEnds, sizeof(g_ninoEvent3AStreakEnds)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3AStreakStarts, sizeof(g_ninoEvent3AStreakStarts)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3AStreakEnds, sizeof(g_ninoEvent3AStreakEnds)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3AStreakStarts, sizeof(g_ninoEvent3AStreakStarts)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3AStreakEnds, sizeof(g_ninoEvent3AStreakEnds)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3AStreakStarts, sizeof(g_ninoEvent3AStreakStarts)},
    {0},
};
