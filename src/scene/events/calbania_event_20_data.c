#include "scalar_types.h"
#include "state_tables.h"

/* 0x80108BD8 */
int16_t g_calbaniaEvent20RiseHeights[60] = {
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   114, 217, 308, 388, 459, 520, 572,
    616, 653, 684, 708, 727, 742, 752, 760, 764, 767, 767, 767, 767, 767, 767, 767, 767, 767, 767, 767,
    767, 767, 767, 767, 764, 760, 752, 742, 727, 708, 684, 653, 616, 572, 520, 459, 388, 308, 217, 114,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_20_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20RiseHeights, sizeof(g_calbaniaEvent20RiseHeights)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20RiseHeights, sizeof(g_calbaniaEvent20RiseHeights)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20RiseHeights, sizeof(g_calbaniaEvent20RiseHeights)},
    {0},
};
