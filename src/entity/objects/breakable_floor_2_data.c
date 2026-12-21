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
