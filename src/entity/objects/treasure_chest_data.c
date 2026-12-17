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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_treasure_chest_data[] = {
    {"DAT/ST0DT.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST0DT.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST0DT.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST0FT.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST0FT.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST0FT.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST12T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_treasureChestDefaultCollisionShape, sizeof(g_treasureChestDefaultCollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST12T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST12T.BIN", (void *)&g_vanishingTreasureChestStates, sizeof(g_vanishingTreasureChestStates)},
    {"DAT/ST13T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST13T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST14T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST14T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST14T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST27T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST27T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST27T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST28T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST28T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST28T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST2DT.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST2DT.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST2DT.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST2ET.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST2ET.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST2ET.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST2FT.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST2FT.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST2FT.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST34T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST34T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST34T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST36T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST36T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST36T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST37T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST37T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST37T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST38T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST38T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST38T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST40T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST40T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST40T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST41T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST41T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST41T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST42T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST42T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST42T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST43T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST43T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST43T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST44T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST44T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST44T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST4AT.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST4AT.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST4AT.BIN", (void *)&g_tutorialTreasureChestStates, sizeof(g_tutorialTreasureChestStates)},
    {"DAT/ST4DT.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST4DT.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST4DT.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST4ET.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST4ET.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST4ET.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST4FT.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST4FT.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST4FT.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {"DAT/ST50T.BIN", (void *)&g_treasureChestCollisionShape, sizeof(g_treasureChestCollisionShape)},
    {"DAT/ST50T.BIN", (void *)&g_treasureChestExtraCollisionShapes, sizeof(g_treasureChestExtraCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_treasureChestStates, sizeof(g_treasureChestStates)},
    {0},
};
