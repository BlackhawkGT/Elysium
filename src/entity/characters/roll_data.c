#include "callback_adapters.h"
#include "collision_shape.h"
#include "game_functions.h"
#include "game_globals.h"
#include "roll.h"
#include "roll_abandoned_mine.h"
#include "roll_talker.h"
#include "scalar_types.h"
#include "state_tables.h"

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

void Roll_Ending_StartAnimation1(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation2WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation3WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation4WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation5WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation6WithFace(Actor *self, EventScene *scene);
void Roll_Ending_PlayAnimation7WithFace(Actor *self, EventScene *scene);
void Roll_SulphurBottom_WalkOnCues(Actor *self, EventScene *scene);
void Roll_SulphurBottom_TalkFromCueTime20(Actor *self, EventScene *scene);

/* 0x800F1CE0 */
ActorSceneFunc g_rollEndingSteps[] = {
    DoNothing,
    Roll_Ending_StartAnimation1,
    Roll_Ending_PlayAnimation2WithFace,
    Roll_Ending_PlayAnimation3WithFace,
    Roll_Ending_PlayAnimation4WithFace,
    Roll_Ending_PlayAnimation5WithFace,
    Roll_Ending_PlayAnimation6WithFace,
    Roll_Ending_PlayAnimation7WithFace,
};

/* 0x800F8E04 */
ActorSceneFunc g_rollSulphurBottomVariants[] = {
    Roll_SulphurBottom_WalkOnCues,
    DoNothing,
    Roll_SulphurBottom_TalkFromCueTime20,
};

/* 0x800F55F8 */
FaceStep g_rollSulphurBottomSceneEyeAnimation0[3] = {
    FACE_SHOW(1, 4),
    FACE_SHOW(2, 4),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F5604 */
FaceStep g_rollSulphurBottomSceneEyeAnimation1[3] = {
    FACE_SHOW(1, 4),
    FACE_SHOW(2, 4),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F5610 */
FaceStep g_rollSulphurBottomSceneEyeAnimation2[3] = {
    FACE_SHOW(5, 3),
    FACE_SHOW(4, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F5638 */
FaceStep g_rollSulphurBottomSceneMouthAnimation0[8] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F5658 */
FaceStep g_rollSulphurBottomSceneMouthAnimation1[8] = {
    FACE_SHOW(5, 4), FACE_SHOW(3, 4), FACE_SHOW(4, 4), FACE_SHOW(3, 4),
    FACE_SHOW(5, 4), FACE_SHOW(4, 4), FACE_SHOW(5, 4), FACE_SHOW_LOOP(3, 4),
};
