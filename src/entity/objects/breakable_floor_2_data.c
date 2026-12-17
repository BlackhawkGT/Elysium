#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FEA84 in DAT/ST2DT.BIN */
uint16_t g_breakableFloorRespawnDelays[4] = {
    90,
    150,
    150,
    90,
};

/* 0x80103A78 in DAT/ST2FT.BIN */
/* An unused second copy of the floor's three collision shapes and its piece spots. */
int16_t g_unusedBreakableFloorData[24] = {
    -256, 256, -64, 0, -256, 256, -100, 100, -64, 0, -100, 100, -64, 64, -64, 64, -64, 64, -2624, 0, 2112, 0, 0, -2624,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_breakable_floor_2_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_breakableFloorRespawnDelays, sizeof(g_breakableFloorRespawnDelays)},
    {"DAT/ST2ET.BIN", (void *)&g_breakableFloorRespawnDelays, sizeof(g_breakableFloorRespawnDelays)},
    {"DAT/ST2FT.BIN", (void *)&g_breakableFloorRespawnDelays, sizeof(g_breakableFloorRespawnDelays)},
    {"DAT/ST2FT.BIN", (void *)&g_unusedBreakableFloorData, sizeof(g_unusedBreakableFloorData)},
    {"DAT/ST58T.BIN", (void *)&g_breakableFloorRespawnDelays, sizeof(g_breakableFloorRespawnDelays)},
    {0},
};
