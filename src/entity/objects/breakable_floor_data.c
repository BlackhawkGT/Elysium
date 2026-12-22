#include "crumbling_floor_states.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "state_tables.h"

void BreakableFloor_Init(Model *self);
void BreakableFloor_BreakAndRespawn(Model *self);
void BreakableFloor_BounceAndVanish(Model *self);

/* 0x800FEA74 in DAT/ST2DT.BIN */
ModelFunc g_breakableFloorStates[] = {
    BreakableFloor_Init,
    BreakableFloor_BreakAndRespawn,
    BreakableFloor_BounceAndVanish,
    RemoveModelState,
};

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

#if MML2_REGION_JP
/* 0x80103AB8 */
uint16_t g_calincaRuinsAppearingFloorTriggers[4] = {
    629,
    630,
    631,
    8738,
};
#else
/* 0x80103AB8 */
uint16_t g_calincaRuinsAppearingFloorTriggers[4] = {
    629,
    630,
    631,
    24434,
};
#endif
