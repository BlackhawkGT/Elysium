#include "crumbling_floor_states.h"
#include "effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"
#include "scalar_types.h"

void BreakableFloor_Init(Model *self);
void BreakableFloor_BreakAndRespawn(Model *self);
void BreakableFloor_BounceAndVanish(Model *self);
void DefenseAreaCrumblingFloor_Init(Model *self);
void DefenseAreaCrumblingFloor_CrumbleUnderPlayer(Model *self);

/* 0x800FEA74 in DAT/ST2DT.BIN */
ModelFunc g_breakableFloorStates[] = {
    BreakableFloor_Init,
    BreakableFloor_BreakAndRespawn,
    BreakableFloor_BounceAndVanish,
    RemoveModelState,
};

/* 0x801013F4 in DAT/ST41T.BIN */
ModelFunc g_defenseAreaCrumblingFloorStates[] = {
    DefenseAreaCrumblingFloor_Init,
    DefenseAreaCrumblingFloor_CrumbleUnderPlayer,
    BreakableFloor_BounceAndVanish,
    RemoveModelState,
};

/* 0x801013E8 in DAT/ST41T.BIN */
int16_t g_breakableFloorDefenseAreaPieceSpots[3][2] = {
    { -2624, 0 },
    { 2112, 0 },
    { 0, -2624 },
};
