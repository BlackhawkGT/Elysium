#include "entity_helpers.h"
#include "joe_steps.h"
#include "small_actors.h"
#include "state_tables.h"
#include "scalar_types.h"

void FloatingTreasure_Init(Actor *self, FloatingTreasureData *data);
void FloatingTreasure_RunStep(Actor *self, FloatingTreasureData *data);

/* 0x80100FA8 in DAT/ST0FT.BIN */
Handler g_floatingTreasureStates[] = {
    FloatingTreasure_Init,
    FloatingTreasure_RunStep,
    RemoveActorState,
};

void FloatingTreasure_WaitToBeExamined(Actor *self, FloatingTreasureData *data);
void FloatingTreasure_WaitForDialogueEnd(Actor *self, FloatingTreasureData *data);

/* 0x80100FB4 in DAT/ST0FT.BIN */
void (*g_floatingTreasureSteps[])(Actor *self, FloatingTreasureData *data) = {
    FloatingTreasure_WaitToBeExamined,
    FloatingTreasure_WaitForDialogueEnd,
};

/* 0x80100F84 in DAT/ST0FT.BIN */
CollisionShape g_floatingTreasureCollisionShape = {
    -32, 32, -128, 0, -32, 32,
};

/* 0x80100F90 in DAT/ST0FT.BIN */
CollisionCylinder g_floatingTreasureExtraCollisionShapes[2] = {
    { 0, 0, 0, 192, -512, 512 },
    { 0, 0, 0, 96, -128, 128 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_pickups_floating_treasure_data[] = {
    {"DAT/ST0FT.BIN", (void *)&g_floatingTreasureCollisionShape, sizeof(g_floatingTreasureCollisionShape)},
    {"DAT/ST0FT.BIN", (void *)&g_floatingTreasureExtraCollisionShapes, sizeof(g_floatingTreasureExtraCollisionShapes)},
    {"DAT/ST0FT.BIN", (void *)&g_floatingTreasureStates, sizeof(g_floatingTreasureStates)},
    {"DAT/ST4FT.BIN", (void *)&g_floatingTreasureCollisionShape, sizeof(g_floatingTreasureCollisionShape)},
    {"DAT/ST4FT.BIN", (void *)&g_floatingTreasureExtraCollisionShapes, sizeof(g_floatingTreasureExtraCollisionShapes)},
    {"DAT/ST4FT.BIN", (void *)&g_floatingTreasureStates, sizeof(g_floatingTreasureStates)},
    {"DAT/ST50T.BIN", (void *)&g_floatingTreasureCollisionShape, sizeof(g_floatingTreasureCollisionShape)},
    {"DAT/ST50T.BIN", (void *)&g_floatingTreasureExtraCollisionShapes, sizeof(g_floatingTreasureExtraCollisionShapes)},
    {"DAT/ST50T.BIN", (void *)&g_floatingTreasureStates, sizeof(g_floatingTreasureStates)},
    {"DAT/ST51T.BIN", (void *)&g_floatingTreasureCollisionShape, sizeof(g_floatingTreasureCollisionShape)},
    {"DAT/ST51T.BIN", (void *)&g_floatingTreasureExtraCollisionShapes, sizeof(g_floatingTreasureExtraCollisionShapes)},
    {"DAT/ST51T.BIN", (void *)&g_floatingTreasureStates, sizeof(g_floatingTreasureStates)},
    {0},
};
