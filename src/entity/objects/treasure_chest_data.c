#include "game_functions.h"
#include "object_functions.h"
#include "state_tables.h"
#include "treasure_chest_vanishing.h"
#include "collision_shape.h"
#include "scalar_types.h"

void TreasureChest_Init(Actor *self);
void TreasureChest_Tutorial_Init(Actor *self);
void TreasureChest_WaitToBeOpened(Actor *self);
void TreasureChest_Tutorial_WaitToBeOpened(Actor *self);

/* 0x800F0EF0 in DAT/ST0DT.BIN */
ActorFunc g_treasureChestStates[] = {
    TreasureChest_Init,
    TreasureChest_WaitToBeOpened,
    DoNothing,
};

ActorFunc g_tutorialTreasureChestStates[] = {
    TreasureChest_Tutorial_Init,
    TreasureChest_Tutorial_WaitToBeOpened,
    DoNothing,
};

void TreasureChest_InitDefaultModel(Actor *self);
void TreasureChest_VanishOnceFlagSet(Actor *self);

/* 0x801079CC */
ActorFunc g_vanishingTreasureChestStates[] = {
    TreasureChest_InitDefaultModel,
    TreasureChest_VanishOnceFlagSet,
};

/* 0x800F0ED8 in DAT/ST0DT.BIN */
CollisionShape g_treasureChestCollisionShape = { -64, 64, -64, 0, -64, 64 };

/* 0x800F0EE4 in DAT/ST0DT.BIN */
CollisionCylinder g_treasureChestExtraCollisionShapes[1] = {
    { 0, 0, 0, 32, -64, 64 },
};

/* 0x801079C0 in DAT/ST12T.BIN */
CollisionShape g_treasureChestDefaultCollisionShape = { -64, 64, -64, 0, -64, 64 };
