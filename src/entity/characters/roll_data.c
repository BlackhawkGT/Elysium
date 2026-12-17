#include "callback_adapters.h"
#include "roll.h"
#include "roll_abandoned_mine.h"
#include "roll_talker.h"
#include "state_tables.h"
#include "game_globals.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Roll_StartIdle(Actor *self, RollData *data);
void Roll_IdleAndLookAtPlayer(Actor *self, RollData *data);
void Roll_TalkToPlayer(Actor *self, RollData *data);
void Roll_AbandonedMine_Init(Actor *self, void *context);
void Roll_AbandonedMine_TurnAlongPath(Actor *self, RollTalkerData *data);
void Roll_AbandonedMine_TalkToPlayer(Actor *self, RollTalkerData *data);
void Roll_AbandonedMine_WalkPath(Actor *self, RollTalkerData *data);

/* 0x800F2008 in DAT/ST04T.BIN */
RollStateFunc g_rollTalkerSteps[] = {
    Roll_StartIdle,
    Roll_IdleAndLookAtPlayer,
    Roll_TalkToPlayer,
};

/* 0x80100F64 */
ActorDataFunc g_rollAbandonedMineStates[] = {
    Roll_AbandonedMine_Init,
    Roll_AbandonedMine_RunTalkerOrWalkerSteps,
    RemoveActorFromDataState,
};

/* 0x80100F78 */
RollTalkerFunc g_rollAbandonedMineWalkerSteps[] = {
    Roll_AbandonedMine_TurnAlongPath,
    Roll_AbandonedMine_TalkToPlayer,
    Roll_AbandonedMine_WalkPath,
};

void Roll_StartTalker(Actor *self);
void Roll_RunTalkerSteps(Actor *self, RollData *data);
void Roll_NinoRoof_Init(Actor *self);
void Roll_NinoRoof_RunRepairSteps(Actor *self);
void Roll_NinoRoof_JumpOffRoof(Actor *self);
void Roll_NinoRoof_RepairRoof(Actor *self);
void Roll_NinoRoof_InterruptRepair(Actor *self);

/* 0x800F2000 in DAT/ST04T.BIN */
Handler g_rollStates[] = {
    Roll_StartTalker,
    Roll_RunTalkerSteps,
};

/* 0x80107638 in DAT/ST1802T.BIN */
ActorFunc g_rollNinoRoofStates[] = {
    Roll_NinoRoof_Init,
    Roll_NinoRoof_RunRepairSteps,
    Roll_NinoRoof_JumpOffRoof,
};

/* 0x80107644 in DAT/ST1802T.BIN */
ActorFunc g_rollNinoRoofRepairSteps[] = {
    Roll_NinoRoof_RepairRoof,
    Roll_NinoRoof_InterruptRepair,
};

void Roll_Variant1_PlayAnimationWhenFlagSet(Actor *self, EventScene *scene);

/* 0x800F2014 */
ActorSceneFunc g_rollVariant1Scenes[] = {
    Roll_Variant1_PlayAnimationWhenFlagSet,
};

/* 0x80100F00 */
CollisionCylinder g_rollAbandonedMineExtraCollisionShapes[1] = {
    { 0, 0, 0, 64, -64, 64 },
};

/* 0x8010767C */
uint8_t g_rollNinoRoofRepairAnimations[48] = {
    2, 6, 2, 3, 4, 3, 2, 3, 2,  5,  2,  3,  2,  3,  2,  4,  2,  6,  5,  6,  4,  3,  2,  4,
    2, 5, 6, 3, 6, 3, 3, 4, 10, 14, 14, 14, 14, 14, 13, 13, 13, 14, 13, 14, 13, 14, 11, 12,
};

/* 0x800F1B18 */
CollisionShape g_rollEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F1B24 */
CollisionCylinder g_rollEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_data[] = {
    {"DAT/ST04T.BIN", (void *)&g_rollStates, sizeof(g_rollStates)},
    {"DAT/ST04T.BIN", (void *)&g_rollTalkerSteps, sizeof(g_rollTalkerSteps)},
    {"DAT/ST04T.BIN", (void *)&g_rollVariant1Scenes, sizeof(g_rollVariant1Scenes)},
    {"DAT/ST0FT.BIN", (void *)&g_rollAbandonedMineExtraCollisionShapes, sizeof(g_rollAbandonedMineExtraCollisionShapes)},
    {"DAT/ST0FT.BIN", (void *)&g_rollAbandonedMineStates, sizeof(g_rollAbandonedMineStates)},
    {"DAT/ST0FT.BIN", (void *)&g_rollAbandonedMineWalkerSteps, sizeof(g_rollAbandonedMineWalkerSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofRepairAnimations, sizeof(g_rollNinoRoofRepairAnimations)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofRepairSteps, sizeof(g_rollNinoRoofRepairSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofStates, sizeof(g_rollNinoRoofStates)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofRepairAnimations, sizeof(g_rollNinoRoofRepairAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofRepairSteps, sizeof(g_rollNinoRoofRepairSteps)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofStates, sizeof(g_rollNinoRoofStates)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofRepairAnimations, sizeof(g_rollNinoRoofRepairAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofRepairSteps, sizeof(g_rollNinoRoofRepairSteps)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofStates, sizeof(g_rollNinoRoofStates)},
    {"DAT/ST1902T.BIN", (void *)&g_rollStates, sizeof(g_rollStates)},
    {"DAT/ST1902T.BIN", (void *)&g_rollTalkerSteps, sizeof(g_rollTalkerSteps)},
    {"DAT/ST19T.BIN", (void *)&g_rollStates, sizeof(g_rollStates)},
    {"DAT/ST19T.BIN", (void *)&g_rollTalkerSteps, sizeof(g_rollTalkerSteps)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingCollisionShape, sizeof(g_rollEndingCollisionShape)},
    {"DAT/ST54T.BIN", (void *)&g_rollEndingExtraCollisionShapes, sizeof(g_rollEndingExtraCollisionShapes)},
    {0},
};
