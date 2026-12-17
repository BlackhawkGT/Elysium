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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_breakable_floor_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_breakableFloorStates, sizeof(g_breakableFloorStates)},
    {"DAT/ST2ET.BIN", (void *)&g_breakableFloorStates, sizeof(g_breakableFloorStates)},
    {"DAT/ST2FT.BIN", (void *)&g_breakableFloorStates, sizeof(g_breakableFloorStates)},
    {"DAT/ST41T.BIN", (void *)&g_breakableFloorDefenseAreaPieceSpots, sizeof(g_breakableFloorDefenseAreaPieceSpots)},
    {"DAT/ST41T.BIN", (void *)&g_defenseAreaCrumblingFloorStates, sizeof(g_defenseAreaCrumblingFloorStates)},
    {"DAT/ST42T.BIN", (void *)&g_breakableFloorDefenseAreaPieceSpots, sizeof(g_breakableFloorDefenseAreaPieceSpots)},
    {"DAT/ST42T.BIN", (void *)&g_defenseAreaCrumblingFloorStates, sizeof(g_defenseAreaCrumblingFloorStates)},
    {"DAT/ST58T.BIN", (void *)&g_breakableFloorStates, sizeof(g_breakableFloorStates)},
    {0},
};
