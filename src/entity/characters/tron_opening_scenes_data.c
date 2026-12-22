#include "character_functions.h"
#include "collision_shape.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "tron_opening_scenes.h"

void Tron_AfterForbiddenIsland_Init(Actor *self);

/* 0x800F3D70 */
ActorFunc g_tronAfterForbiddenIslandStates[] = {
    Tron_AfterForbiddenIsland_Init,
    Tron_AfterForbiddenIsland_RunVariantSceneStep,
    RemoveActorState,
};

void Tron_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Tron_RunTalkingSceneFromAnimation0(Actor *self, EventScene *scene);
void Tron_RunTalkingSceneFromAnimation2(Actor *self, EventScene *scene);
void Tron_RunSceneFromAnimation1(Actor *self, EventScene *scene);

/* 0x800F12B8 */
SceneActorFunc g_tronOpeningPart1Scenes[] = {
    Tron_ApplySceneCues,
};

/* 0x800F5490 */
ActorSceneFunc g_tronSulphurBottomSceneVariants[] = {
    Tron_RunTalkingSceneFromAnimation0,
    Tron_RunTalkingSceneFromAnimation2,
};

/* 0x800F5D6C */
ActorSceneFunc g_tronOpeningPart2Variants[] = {
    Tron_RunSceneFromAnimation1,
};

/* 0x800F3DA8 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3DAC */
FaceStep g_tronAfterForbiddenIslandEyeAnimation1[1] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F3DB0 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation2[4] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_LOOP(3, 3),
};

/* 0x800F3DC0 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation3[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3DC4 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation4[1] = {
    FACE_SHOW_STOP(7, 1),
};

/* 0x800F3DC8 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation5[1] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F3DCC */
FaceStep g_tronAfterForbiddenIslandEyeAnimation6[1] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F3DD0 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation7[1] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F3DD4 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation8[1] = {
    FACE_SHOW_STOP(2, 1),
};

/* 0x800F3DD8 */
FaceStep g_tronAfterForbiddenIslandEyeAnimation9[1] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F3DDC */
FaceStep g_tronAfterForbiddenIslandEyeAnimation10[1] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F3DE0 */
FaceAnimation g_tronAfterForbiddenIslandEyeAnimations[] = {
    g_tronAfterForbiddenIslandEyeAnimation0,  g_tronAfterForbiddenIslandEyeAnimation1,
    g_tronAfterForbiddenIslandEyeAnimation2,  g_tronAfterForbiddenIslandEyeAnimation3,
    g_tronAfterForbiddenIslandEyeAnimation4,  g_tronAfterForbiddenIslandEyeAnimation5,
    g_tronAfterForbiddenIslandEyeAnimation6,  g_tronAfterForbiddenIslandEyeAnimation7,
    g_tronAfterForbiddenIslandEyeAnimation8,  g_tronAfterForbiddenIslandEyeAnimation9,
    g_tronAfterForbiddenIslandEyeAnimation10,
};

/* 0x800F3E0C */
FaceStep g_tronAfterForbiddenIslandMouthAnimation0[1] = {
    FACE_SHOW_STOP(6, 1),
};

/* 0x800F3E10 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation1[8] = {
    FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW(1, 3),
    FACE_SHOW(3, 3), FACE_SHOW(2, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(1, 3),
};

/* 0x800F3E30 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation2[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3E34 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation3[5] = {
    FACE_SHOW(1, 2), FACE_SHOW(0, 18), FACE_SHOW(1, 3), FACE_SHOW(0, 2), FACE_SHOW_STOP(1, 3),
};

/* 0x800F3E48 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation4[2] = {
    FACE_SHOW(1, 6),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3E50 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation5[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3E54 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation6[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3E58 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation7[8] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F3E78 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation8[1] = {
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F3E7C */
FaceStep g_tronAfterForbiddenIslandMouthAnimation9[8] = {
    FACE_SHOW(6, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW(4, 3),
    FACE_SHOW(6, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW_LOOP(4, 3),
};

/* 0x800F3E9C */
FaceStep g_tronAfterForbiddenIslandMouthAnimation10[1] = {
    FACE_SHOW_STOP(1, 1),
};

/* 0x800F3EA0 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation11[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3EA4 */
FaceStep g_tronAfterForbiddenIslandMouthAnimation12[1] = {
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F3EA8 */
FaceAnimation g_tronAfterForbiddenIslandMouthAnimations[] = {
    g_tronAfterForbiddenIslandMouthAnimation0,  g_tronAfterForbiddenIslandMouthAnimation1,
    g_tronAfterForbiddenIslandMouthAnimation2,  g_tronAfterForbiddenIslandMouthAnimation3,
    g_tronAfterForbiddenIslandMouthAnimation4,  g_tronAfterForbiddenIslandMouthAnimation5,
    g_tronAfterForbiddenIslandMouthAnimation6,  g_tronAfterForbiddenIslandMouthAnimation7,
    g_tronAfterForbiddenIslandMouthAnimation8,  g_tronAfterForbiddenIslandMouthAnimation9,
    g_tronAfterForbiddenIslandMouthAnimation10, g_tronAfterForbiddenIslandMouthAnimation11,
    g_tronAfterForbiddenIslandMouthAnimation12,
};

/* 0x800F3EEC */
FaceCue g_tronSceneAnimation12To13EyeCues[2] = {
    { 0, 5, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F3EF4 */
FaceCue g_tronSceneAnimation12To13MouthCues[9] = {
    { 0, 0, 0 },   { 240, 1, 0 }, { 246, 0, 0 }, { 260, 1, 0 },           { 270, 0, 0 },
    { 280, 1, 0 }, { 300, 0, 0 }, { 320, 3, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800F3F5C */
FaceCue g_tronSceneAnimationFrom4MouthCues[3] = {
    { 0, 5, 0 },
    { 70, 8, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F5498 */
CollisionShape g_tronTalkingCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5D70 */
CollisionShape g_tronSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F62B4 */
SceneActorData *g_tronMotionTrack = 0;

void Tron_SceneAnimation11(Actor *self);
void Tron_SceneAnimation12To13(Actor *self);
void Tron_SceneRandomIdle(Actor *self);
void Tron_SceneAnimationFrom4(Actor *self);
void Tron_SceneAnimation5To7(Actor *self);
void Tron_SceneAnimation9To10(Actor *self);

/* 0x800F3D7C */
ActorFunc g_tronAfterForbiddenIslandVariant0SceneSteps[] = {
    Tron_SceneAnimation11,
    Tron_SceneAnimation12To13,
};

/* 0x800F3D84 */
ActorFunc g_tronAfterForbiddenIslandVariant1SceneSteps[] = {
    Tron_SceneRandomIdle,
};

/* 0x800F3D88 */
ActorFunc g_tronAfterForbiddenIslandVariant2SceneSteps[] = {
    Tron_SceneAnimationFrom4, 0, Tron_SceneAnimation5To7, 0, Tron_SceneAnimation9To10,
};

/* 0x800F3D9C */
ActorFunc *g_tronAfterForbiddenIslandSceneSteps[3] = {
    g_tronAfterForbiddenIslandVariant0SceneSteps,
    g_tronAfterForbiddenIslandVariant1SceneSteps,
    g_tronAfterForbiddenIslandVariant2SceneSteps,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_tron_opening_scenes_data[] = {
    {"DAT/ST1CT.BIN", &g_tronMotionTrack, sizeof(g_tronMotionTrack)},
    {0},
};
