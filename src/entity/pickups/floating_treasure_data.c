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
