#include "roll_cutscenes.h"
#include "bola_calls.h"
#include "callback_adapters.h"
#include "state_tables.h"
#include "tron_story.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "collision_shape.h"

void Roll_NinoArrival_RunVariant(Actor *self);
void Roll_FlutterBeforeElysium_PlayCuedMotion(Actor *self, EventScene *scene);

/* 0x800ED86C in DAT/ST39T.BIN */
ActorSceneFunc g_rollFlutterBeforeElysiumVariants[1] = {
    Roll_FlutterBeforeElysium_PlayCuedMotion,
};

void Roll_NinoArrival_Init(Actor *self);
void Roll_FlyingShipDockScene_Init(Actor *self);
void Roll_FlyingShipDockScene_RunVariant(Actor *self);

/* 0x800F2624 in DAT/ST46T.BIN */
ActorFunc g_rollNinoArrivalStates[] = {
    Roll_NinoArrival_Init,
    Roll_NinoArrival_RunVariant,
};

/* 0x80106C38 in DAT/ST1703T.BIN */
ActorFunc g_rollFlyingShipDockSceneStates[] = {
    Roll_FlyingShipDockScene_Init,
    Roll_FlyingShipDockScene_RunVariant,
};

void Roll_AfterGeetzBattle_PlayCuedMotion(Actor *self, EventScene *scene);
void Roll_NinoArrival_PlayCuedMotion(Actor *self);
void Roll_SulphurBottom_Init(Actor *self, EventScene *scene);
void Roll_SulphurBottom_RunVariant(Actor *self, EventScene *scene);
void Roll_FlyingShipDockScene_WaitForCue1(Actor *self);
void Roll_FlyingShipDockScene_WaitForCueTime452(Actor *self);
void Roll_FlyingShipDockScene_TalkOnCue2(Actor *self);
void Roll_FlyingShipDockScene_WalkAwayOnCue5(Actor *self);
void Roll_NinoRoofScene_AnimateByCueTime(Actor *self);
void Roll_NinoRoofScene_TalkOnCues(Actor *self);
void Roll_NinoRoofScene_RunCueStep(Actor *self);
void Roll_NinoRoofScene_ClearCueAtTime160(Actor *self);
void Roll_NinoRoofScene_WaitForCue3(Actor *self);
void Roll_NinoRoofScene_PlayCueMotion(Actor *self);
void Roll_NinoRoofScene_WaitForCueTime400(Actor *self);

/* 0x800F1CB8 in DAT/ST52T.BIN */
ActorSceneFunc g_rollAfterGeetzBattleVariants[] = {
    Roll_AfterGeetzBattle_PlayCuedMotion,
};

/* 0x800F262C in DAT/ST46T.BIN */
ActorFunc g_rollNinoArrivalVariants[] = {
    Roll_NinoArrival_PlayCuedMotion,
};

/* 0x800F8DF8 in DAT/ST4BT.BIN */
Handler g_rollSulphurBottomStates[] = {
    Roll_SulphurBottom_Init,
    Roll_SulphurBottom_RunVariant,
    RemoveActorState,
};

/* 0x80106C40 in DAT/ST1703T.BIN */
ActorFunc g_rollFlyingShipDockSceneTalkSteps[] = {
    Roll_FlyingShipDockScene_WaitForCue1,
    Roll_FlyingShipDockScene_WaitForCueTime452,
    Roll_FlyingShipDockScene_TalkOnCue2,
};

/* 0x80106C4C in DAT/ST1703T.BIN */
ActorFunc g_rollFlyingShipDockSceneWalkAwaySteps[] = {
    Roll_FlyingShipDockScene_WalkAwayOnCue5,
};

/* 0x80107300 in DAT/ST1802T.BIN */
ActorFunc g_rollNinoRoofSceneVariants[] = {
    Roll_NinoRoofScene_AnimateByCueTime,  DoNothing, Roll_NinoRoofScene_TalkOnCues, Roll_NinoRoofScene_RunCueStep,
    Roll_NinoRoofScene_ClearCueAtTime160,
};

/* 0x80107314 in DAT/ST1802T.BIN */
ActorFunc g_rollNinoRoofSceneCueSteps[] = {
    Roll_NinoRoofScene_WaitForCue3,
    Roll_NinoRoofScene_PlayCueMotion,
    Roll_NinoRoofScene_WaitForCueTime400,
};

/* 0x800F25E0 */
CollisionShape g_rollNinoArrivalCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x80106BD0 */
CollisionShape g_rollFlyingShipDockSceneCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_roll_cutscenes_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneCollisionShape, sizeof(g_rollFlyingShipDockSceneCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneStates, sizeof(g_rollFlyingShipDockSceneStates)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneTalkSteps, sizeof(g_rollFlyingShipDockSceneTalkSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_rollFlyingShipDockSceneWalkAwaySteps, sizeof(g_rollFlyingShipDockSceneWalkAwaySteps)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneCollisionShape, sizeof(g_rollFlyingShipDockSceneCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneStates, sizeof(g_rollFlyingShipDockSceneStates)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneTalkSteps, sizeof(g_rollFlyingShipDockSceneTalkSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_rollFlyingShipDockSceneWalkAwaySteps, sizeof(g_rollFlyingShipDockSceneWalkAwaySteps)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneCollisionShape, sizeof(g_rollFlyingShipDockSceneCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneStates, sizeof(g_rollFlyingShipDockSceneStates)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneTalkSteps, sizeof(g_rollFlyingShipDockSceneTalkSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_rollFlyingShipDockSceneWalkAwaySteps, sizeof(g_rollFlyingShipDockSceneWalkAwaySteps)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneCollisionShape, sizeof(g_rollFlyingShipDockSceneCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneStates, sizeof(g_rollFlyingShipDockSceneStates)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneTalkSteps, sizeof(g_rollFlyingShipDockSceneTalkSteps)},
    {"DAT/ST17T.BIN", (void *)&g_rollFlyingShipDockSceneWalkAwaySteps, sizeof(g_rollFlyingShipDockSceneWalkAwaySteps)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofSceneCueSteps, sizeof(g_rollNinoRoofSceneCueSteps)},
    {"DAT/ST1802T.BIN", (void *)&g_rollNinoRoofSceneVariants, sizeof(g_rollNinoRoofSceneVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofSceneCueSteps, sizeof(g_rollNinoRoofSceneCueSteps)},
    {"DAT/ST1804T.BIN", (void *)&g_rollNinoRoofSceneVariants, sizeof(g_rollNinoRoofSceneVariants)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofSceneCueSteps, sizeof(g_rollNinoRoofSceneCueSteps)},
    {"DAT/ST18T.BIN", (void *)&g_rollNinoRoofSceneVariants, sizeof(g_rollNinoRoofSceneVariants)},
    {"DAT/ST3901T.BIN", (void *)&g_rollFlutterBeforeElysiumVariants, sizeof(g_rollFlutterBeforeElysiumVariants)},
    {"DAT/ST39T.BIN", (void *)&g_rollFlutterBeforeElysiumVariants, sizeof(g_rollFlutterBeforeElysiumVariants)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalCollisionShape, sizeof(g_rollNinoArrivalCollisionShape)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalStates, sizeof(g_rollNinoArrivalStates)},
    {"DAT/ST46T.BIN", (void *)&g_rollNinoArrivalVariants, sizeof(g_rollNinoArrivalVariants)},
    {"DAT/ST4BT.BIN", (void *)&g_rollSulphurBottomStates, sizeof(g_rollSulphurBottomStates)},
    {"DAT/ST52T.BIN", (void *)&g_rollAfterGeetzBattleVariants, sizeof(g_rollAfterGeetzBattleVariants)},
    {0},
};
