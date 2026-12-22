#include "game_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80101404 in DAT/ST41T.BIN */
int16_t g_crumblingFloorRespawnDelays[4] = {
    90,
    150,
    150,
    90,
};

/* 0x801013C4 in DAT/ST41T.BIN */
CollisionShape g_defenseAreaCrumblingFloorCollisionShape = { -256, 256, -64, 0, -256, 256 };

/* 0x801013D0 in DAT/ST41T.BIN */
CollisionShape g_defenseAreaCrumblingFloorKind1CollisionShape = { -60, 60, -64, 0, -60, 60 };

/* 0x801013DC in DAT/ST41T.BIN */
uint8_t g_defenseAreaCrumblingFloorModels[4] = {
    0,
    7,
    6,
    0,
};

/* 0x801013E0 in DAT/ST41T.BIN */
uint8_t g_defenseAreaCrumblingFloorKindModels[8] = {
    0, 1, 2, 3, 4, 5, 6, 0,
};

void BreakableFloor_BounceAndVanish(Model *self);
void DefenseAreaCrumblingFloor_Init(Model *self);
void DefenseAreaCrumblingFloor_CrumbleUnderPlayer(Model *self);

/* 0x801013F4 in DAT/ST41T.BIN */
ModelFunc g_defenseAreaCrumblingFloorStates[] = {
    DefenseAreaCrumblingFloor_Init,
    DefenseAreaCrumblingFloor_CrumbleUnderPlayer,
    BreakableFloor_BounceAndVanish,
    RemoveModelState,
};

/* 0x801013E8 in DAT/ST41T.BIN */
int16_t g_defenseAreaCrumblingFloorPieceSpots[3][2] = {
    { -2624, 0 },
    { 2112, 0 },
    { 0, -2624 },
};
