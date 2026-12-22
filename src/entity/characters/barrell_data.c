#include "barrell_opening_work.h"
#include "barrell_scene.h"
#include "collision_shape.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "state_tables.h"

void Barrell_InitSceneActor(Actor *self, EventScene *scene);
void Barrell_SceneAnimation12To14(Actor *self);
void Barrell_SceneAnimation6(Actor *self);
void Barrell_SceneAnimation7To8(Actor *self);
void Barrell_SceneWalkAnimation9To10(Actor *self);
void Barrell_SceneAnimation11To16(Actor *self);
void Barrell_SceneAnimation0To2(Actor *self);
void Barrell_SceneAnimation3To5(Actor *self);
void Barrell_SulphurBottomScene_Stand(Actor *self, EventScene *scene);
void Barrell_SulphurBottomScene_Stand2(Actor *self, EventScene *scene);

/* 0x800F1DE0 */
ActorSceneFunc g_barrellAfterGeetzBattleVariants[] = {
    Barrell_InitSceneActor,
};

/* 0x800F36F4 */
ActorFunc g_barrellAfterForbiddenIslandVariant0SceneSteps[] = {
    Barrell_SceneAnimation12To14,
};

/* 0x800F36F8 */
ActorFunc g_barrellAfterForbiddenIslandVariant1SceneSteps[] = {
    0,
    0,
    Barrell_SceneAnimation6,
    0,
    Barrell_SceneAnimation7To8,
    0,
    Barrell_SceneWalkAnimation9To10,
    Barrell_SceneAnimation11To16,
};

/* 0x800F3718 */
ActorFunc g_barrellAfterForbiddenIslandVariant2SceneSteps[] = {
    Barrell_SceneAnimation0To2,
    0,
    Barrell_SceneAnimation3To5,
};

/* 0x800F5398 */
ActorSceneFunc g_barrellSulphurBottomSceneVariants[] = {
    Barrell_SulphurBottomScene_TalkOnCue2,
    Barrell_SulphurBottomScene_Stand,
    Barrell_SulphurBottomScene_Stand2,
};

/* 0x800F3724 */
ActorFunc *g_barrellAfterForbiddenIslandSceneSteps[] = {
    g_barrellAfterForbiddenIslandVariant0SceneSteps,
    g_barrellAfterForbiddenIslandVariant1SceneSteps,
    g_barrellAfterForbiddenIslandVariant2SceneSteps,
};

void Barrell_Ending_Init(Actor *self);
void Barrell_Ending_RunStep(Actor *self);
void Barrell_AfterForbiddenIsland_Init(Actor *self);
void Barrell_AfterForbiddenIsland_RunSceneStepAndAnimate(Actor *self);
void Barrell_SulphurBottom_Init(Actor *self, EventScene *scene);
void Barrell_RunVariant(Actor *self, EventScene *scene);

/* 0x800F36E8 */
ActorFunc g_barrellAfterForbiddenIslandStates[] = {
    Barrell_AfterForbiddenIsland_Init,
    Barrell_AfterForbiddenIsland_RunSceneStepAndAnimate,
    RemoveActorState,
};

/* 0x800F2000 */
ActorSceneFunc g_barrellEndingStates[] = {
    Barrell_Ending_Init,
    Barrell_Ending_RunStep,
    RemoveActorState,
};

/* 0x800F90A4 */
ActorSceneFunc g_barrellSulphurBottomStates[] = {
    Barrell_SulphurBottom_Init,
    Barrell_RunVariant,
    RemoveActorState,
};

void Barrell_ApplySceneCues(Actor *self, BarrellOpeningWork *motion, EventScene *scene);
void Barrell_ApplySecondSceneCues(Actor *self, BarrellOpeningWork *motion, EventScene *scene);

/* 0x800F10B8 */
BarrellSceneFunc g_barrellOpeningPart1Scenes[] = {
    Barrell_ApplySceneCues,
    Barrell_ApplySecondSceneCues,
};

/* 0x800F53B0 */
FaceStep g_barrellUnusedEyeSteps[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F53B4 */
FaceAnimation g_barrellUnusedEyes[1] = {
    g_barrellUnusedEyeSteps,
};

/* 0x800F53B8 */
FaceStep g_barrellUnusedMouthSteps[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F53BC */
FaceAnimation g_barrellUnusedMouth[1] = {
    g_barrellUnusedMouthSteps,
};

/* 0x800F1DF0 */
FaceStep g_barrellAfterGeetzBattleUnusedEyeSteps[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F1DF4 */
FaceAnimation g_barrellAfterGeetzBattleUnusedEyes[1] = {
    g_barrellAfterGeetzBattleUnusedEyeSteps,
};

/* 0x800F1DF8 */
FaceStep g_barrellAfterGeetzBattleUnusedMouthSteps[8] = {
    /* 0 */ FACE_SHOW(2, 4),
    /* 1 */ FACE_SHOW(0, 4),
    /* 2 */ FACE_SHOW(1, 4),
    /* 3 */ FACE_SHOW(0, 4),
    /* 4 */ FACE_SHOW(2, 4),
    /* 5 */ FACE_SHOW(1, 4),
    /* 6 */ FACE_SHOW(2, 4),
    /* 7 */ FACE_SHOW_LOOP(0, 4),
};

/* 0x800F1E18 */
FaceAnimation g_barrellAfterGeetzBattleUnusedMouth[1] = {
    g_barrellAfterGeetzBattleUnusedMouthSteps,
};

/* 0x800F10C0 */
FaceStep g_barrellOpeningPart1PartSwap0[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F10C4 */
FaceStep g_barrellOpeningPart1PartSwap1[1] = {
    /* 0 */ FACE_SHOW_STOP(1, 1),
};

/* 0x800F10C8 */
FaceStep g_barrellOpeningPart1PartSwap2[4] = {
    /* 0 */ FACE_SHOW(1, 4),
    /* 1 */ FACE_SHOW(0, 3),
    /* 2 */ FACE_SHOW(1, 3),
    /* 3 */ FACE_SHOW_LOOP(0, 4),
};

/* 0x800F10D8 */
FaceAnimation g_barrellOpeningPart1PartSwaps[3] = {
    g_barrellOpeningPart1PartSwap0,
    g_barrellOpeningPart1PartSwap1,
    g_barrellOpeningPart1PartSwap2,
};

/* 0x800F10AC */
CollisionShape g_barrellOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F1DE4 */
CollisionShape g_barrellAfterGeetzBattleCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F1FDC */
CollisionShape g_barrellEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F1FE8 */
CollisionCylinder g_barrellEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F37E4 */
FaceCue g_barrellSceneWalkAnimation9To10EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F37EC */
FaceCue g_barrellSceneWalkAnimation9To10MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F1FF4 */
uint16_t g_barrellEndingTalkCues[3][2] = {
    { 31, 1 },
    { 202, 2 },
    { 0xFFFF, 0 },
};

/* 0x800F62A0 */
BarrellMotion *g_barrellMotion = 0;

/* 0x800F200C */
ActorSceneFunc g_barrellEndingSteps[] = {
    Barrell_Ending_CloseMouth,
    Barrell_Ending_TalkOnCues,
};

void Barrell_SulphurBottomDeck_Variant0_ReactToCues(Actor *self, EventScene *scene);
void Barrell_SulphurBottomDeck_Variant1_ReactToCues(Actor *self, EventScene *scene);
void Barrell_SulphurBottomDeck_Variant2_ReactToCues(Actor *self, EventScene *scene);

/* 0x800F90B0 */
ActorSceneFunc g_barrellVariants[] = {
    Barrell_SulphurBottomDeck_Variant0_ReactToCues,
    Barrell_SulphurBottomDeck_Variant1_ReactToCues,
    Barrell_SulphurBottomDeck_Variant2_ReactToCues,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_barrell_data[] = {
    {"DAT/ST1CT.BIN", &g_barrellMotion, sizeof(g_barrellMotion)},
    {0},
};
