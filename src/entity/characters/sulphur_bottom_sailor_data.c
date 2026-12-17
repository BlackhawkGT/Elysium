#include "entity.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "sulphur_bottom_sailor_scene.h"
#include "sulphur_bottom_sailor_states.h"
#include "collision_shape.h"
#include "scalar_types.h"

void SulphurBottomSailor_SceneAnimation1(Actor *self, SceneActorAnimationData *motion, EventScene *scene);
void SulphurBottomSailor_SceneWalkAnimation2(Actor *self, SceneActorAnimationData *motion, EventScene *scene);
void SulphurBottomSailor_SceneWalkAnimation3(Actor *self, SceneActorAnimationData *motion, EventScene *scene);
void SulphurBottomSailor_SceneAnimation4(Actor *self, SceneActorAnimationData *motion, EventScene *unusedScene);
void SulphurBottomSailor_SceneAnimation2(Actor *self);
void SulphurBottomSailor_SceneAnimation2To3(Actor *self);
void SulphurBottomSailor_SceneAnimation0To1(Actor *self);

/* 0x800F10F0 */
SceneActorAnimationFunc g_sulphurBottomSailorOpeningPart1States[] = {
    SulphurBottomSailor_SceneAnimation1,
    SulphurBottomSailor_SceneWalkAnimation2,
    SulphurBottomSailor_SceneWalkAnimation3,
    SulphurBottomSailor_SceneAnimation4,
};

/* 0x800F3858 */
ActorFunc g_sulphurBottomSailorAfterForbiddenIslandVariant0SceneSteps[] = {
    0, 0, 0, 0, 0, 0, 0, SulphurBottomSailor_SceneAnimation2,
};

/* 0x800F3878 */
ActorFunc g_sulphurBottomSailorAfterForbiddenIslandVariant1SceneSteps[] = {
    0, 0, 0, 0, 0, 0, 0, SulphurBottomSailor_SceneAnimation2To3,
};

/* 0x800F3898 */
ActorFunc g_sulphurBottomSailorAfterForbiddenIslandVariant2SceneSteps[] = {
    0,
    SulphurBottomSailor_SceneAnimation0To1,
};

void SulphurBottomSailor_AfterForbiddenIsland_Init(Actor *self);

/* 0x800F384C */
ActorFunc g_sulphurBottomSailorAfterForbiddenIslandStates[] = {
    SulphurBottomSailor_AfterForbiddenIsland_Init,
    SulphurBottomSailor_AfterForbiddenIsland_RunSceneStep,
    RemoveActorState,
};

/* 0x800F38A0 */
ActorFunc *g_sulphurBottomSailorAfterForbiddenIslandSceneSteps[] = {
    g_sulphurBottomSailorAfterForbiddenIslandVariant0SceneSteps,
    g_sulphurBottomSailorAfterForbiddenIslandVariant1SceneSteps,
    g_sulphurBottomSailorAfterForbiddenIslandVariant2SceneSteps,
};

/* 0x800F38AC */
FaceStep g_sulphurBottomSailorAfterForbiddenIslandUnusedEyeSteps[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F38B0 */
FaceAnimation g_sulphurBottomSailorAfterForbiddenIslandUnusedEyes[1] = {
    g_sulphurBottomSailorAfterForbiddenIslandUnusedEyeSteps,
};

/* 0x800F38B4 */
FaceStep g_sulphurBottomSailorUnusedFace0[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F38B8 */
FaceStep g_sulphurBottomSailorUnusedFace1[2] = {
    /* 0 */ FACE_SHOW(0, 3),
    /* 1 */ FACE_SHOW_LOOP(1, 3),
};

/* 0x800F38C0 */
FaceAnimation g_sulphurBottomSailorUnusedFaces[2] = {
    g_sulphurBottomSailorUnusedFace0,
    g_sulphurBottomSailorUnusedFace1,
};

/* 0x800F53D0 */
FaceStep g_sulphurBottomSailorUnusedEyeSteps[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F53D4 */
FaceAnimation g_sulphurBottomSailorUnusedEyes[1] = {
    g_sulphurBottomSailorUnusedEyeSteps,
};

/* 0x800F53D8 */
FaceStep g_sulphurBottomSailorUnusedMouthSteps[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

/* 0x800F53DC */
FaceAnimation g_sulphurBottomSailorUnusedMouth[1] = {
    g_sulphurBottomSailorUnusedMouthSteps,
};

void SulphurBottomSailor_InitSecondScript(Actor *self, EventScene *scene);

/* 0x800F53C0 */
ActorSceneFunc g_sulphurBottomSailorGrampsShipSceneVariants[] = {
    SulphurBottomSailor_InitSecondScript,
};

void SulphurBottomSailor_InitWithAnimationFromVariant(Actor *self);
void SulphurBottomSailor_InitAndWalk(Actor *self, EventScene *scene);
void SulphurBottomSailor_InitAnimation3WithUnit(Actor *self, EventScene *scene);
void SulphurBottomSailor_InitAnimation4WithUnit(Actor *self, EventScene *scene);
void SulphurBottomSailor_InitAnimation5(Actor *self, EventScene *scene);
void SulphurBottomSailor_InitAnimation6(Actor *self, EventScene *scene);

/* 0x800F5AC0 */
Handler g_sulphurBottomSailorOpeningPart2Variants[] = {
    SulphurBottomSailor_InitWithAnimationFromVariant,
    SulphurBottomSailor_InitAndWalk,
    SulphurBottomSailor_InitAnimation3WithUnit,
    SulphurBottomSailor_InitAnimation4WithUnit,
    SulphurBottomSailor_InitAnimation5,
    SulphurBottomSailor_InitAnimation6,
};

/* 0x800F53C4 */
CollisionShape g_sulphurBottomSailorSecondCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F62A4 */
SceneActorData *g_sulphurBottomSailorMotionTrack = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_sulphur_bottom_sailor_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_sulphurBottomSailorOpeningPart1States, sizeof(g_sulphurBottomSailorOpeningPart1States)},
    {"DAT/ST03T.BIN", (void *)&g_sulphurBottomSailorOpeningPart2Variants, sizeof(g_sulphurBottomSailorOpeningPart2Variants)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorAfterForbiddenIslandSceneSteps, sizeof(g_sulphurBottomSailorAfterForbiddenIslandSceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorAfterForbiddenIslandStates, sizeof(g_sulphurBottomSailorAfterForbiddenIslandStates)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorAfterForbiddenIslandUnusedEyeSteps, sizeof(g_sulphurBottomSailorAfterForbiddenIslandUnusedEyeSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorAfterForbiddenIslandUnusedEyes, sizeof(g_sulphurBottomSailorAfterForbiddenIslandUnusedEyes)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorAfterForbiddenIslandVariant0SceneSteps, sizeof(g_sulphurBottomSailorAfterForbiddenIslandVariant0SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorAfterForbiddenIslandVariant1SceneSteps, sizeof(g_sulphurBottomSailorAfterForbiddenIslandVariant1SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorAfterForbiddenIslandVariant2SceneSteps, sizeof(g_sulphurBottomSailorAfterForbiddenIslandVariant2SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorMotionTrack, sizeof(g_sulphurBottomSailorMotionTrack)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorUnusedFace0, sizeof(g_sulphurBottomSailorUnusedFace0)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorUnusedFace1, sizeof(g_sulphurBottomSailorUnusedFace1)},
    {"DAT/ST1CT.BIN", (void *)&g_sulphurBottomSailorUnusedFaces, sizeof(g_sulphurBottomSailorUnusedFaces)},
    {"DAT/ST3AT.BIN", (void *)&g_sulphurBottomSailorGrampsShipSceneVariants, sizeof(g_sulphurBottomSailorGrampsShipSceneVariants)},
    {"DAT/ST3AT.BIN", (void *)&g_sulphurBottomSailorSecondCollisionShape, sizeof(g_sulphurBottomSailorSecondCollisionShape)},
    {"DAT/ST3AT.BIN", (void *)&g_sulphurBottomSailorUnusedEyeSteps, sizeof(g_sulphurBottomSailorUnusedEyeSteps)},
    {"DAT/ST3AT.BIN", (void *)&g_sulphurBottomSailorUnusedEyes, sizeof(g_sulphurBottomSailorUnusedEyes)},
    {"DAT/ST3AT.BIN", (void *)&g_sulphurBottomSailorUnusedMouth, sizeof(g_sulphurBottomSailorUnusedMouth)},
    {"DAT/ST3AT.BIN", (void *)&g_sulphurBottomSailorUnusedMouthSteps, sizeof(g_sulphurBottomSailorUnusedMouthSteps)},
    {0},
};
