#include "bluecher_scenes.h"
#include "callback_adapters.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_scene.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"

void Bluecher_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Bluecher_ApplySecondSceneCues(Actor *self, SceneActorData *motion, EventScene *scene);
void Bluecher_SceneAnimation18To19(Actor *self);
void Bluecher_SceneAnimation8To9(Actor *self);
void Bluecher_SceneAnimation10To11(Actor *self);
void Bluecher_SceneWalkAnimation15To16(Actor *self);
void Bluecher_SceneAnimation0To2(Actor *self);
void Bluecher_SceneAnimation3To4(Actor *self);
void Bluecher_SceneAnimation5To7(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue1(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant0_DropToFloorOnCue2(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant1_StartAnimation10OnCue0(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant1_TalkOnCue1(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue1(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue2(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue3(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue4(Actor *self);
void GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue5(Actor *self);

/* 0x800F0F1C */
SceneActorFunc g_bluecherOpeningPart1Scenes[] = {
    Bluecher_ApplySceneCues,
    Bluecher_ApplySecondSceneCues,
};

/* 0x800F33AC */
ActorFunc g_bluecherVariant0SceneSteps[] = {
    Bluecher_SceneAnimation18To19,
};

/* 0x800F33B0 */
ActorFunc g_bluecherVariant1SceneSteps[] = {
    0,
    0,
    Bluecher_SceneAnimation8To9,
    0,
    Bluecher_SceneAnimation10To11,
    0,
    Bluecher_SceneAnimation12To14,
    Bluecher_SceneWalkAnimation15To16,
};

/* 0x800F33D0 */
ActorFunc g_bluecherVariant2SceneSteps[] = {
    Bluecher_SceneAnimation0To2,
    Bluecher_SceneAnimation3To4,
    Bluecher_SceneAnimation5To7,
};

/* 0x800F4410 */
ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant0SceneSteps[] = {
    GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue0,
    GeetzHumanForm_AfterForbiddenIsland_Variant0_TalkOnCue1,
    GeetzHumanForm_AfterForbiddenIsland_Variant0_DropToFloorOnCue2,
};

/* 0x800F441C */
ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant1SceneSteps[] = {
    GeetzHumanForm_AfterForbiddenIsland_Variant1_StartAnimation10OnCue0,
    GeetzHumanForm_AfterForbiddenIsland_Variant1_TalkOnCue1,
};

/* 0x800F4424 */
ActorFunc g_geetzHumanFormAfterForbiddenIslandVariant2SceneSteps[] = {
    0,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue1,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue2,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue3,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue4,
    GeetzHumanForm_AfterForbiddenIsland_Variant2_TalkOnCue5,
};

void Bluecher_InitWithDualMotion(Actor *self, EventScene *scene);
void Bluecher_OpeningPart2_Variant0(Actor *self, EventScene *scene);
void Bluecher_OpeningPart2_Variant1(Actor *self, EventScene *scene);
void Bluecher_OpeningPart2_Variant2(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_Init(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_RunVariant(Actor *self, EventScene *scene);

/* 0x800F1D8C */
ActorSceneFunc g_bluecherAfterGeetzBattleVariants[] = {
    Bluecher_InitWithDualMotion,
};

/* 0x800F5798 */
ActorSceneFunc g_bluecherOpeningPart2Variants[] = {
    Bluecher_OpeningPart2_Variant0,
    Bluecher_OpeningPart2_Variant1,
    Bluecher_OpeningPart2_Variant2,
};

/* 0x800F908C */
Handler g_bluecherSulphurBottomStates[] = {
    Bluecher_SulphurBottom_Init,
    Bluecher_SulphurBottom_RunVariant,
    RemoveActorState,
};

/* 0x800F33DC */
ActorFunc *g_bluecherSceneSteps[] = {
    g_bluecherVariant0SceneSteps,
    g_bluecherVariant1SceneSteps,
    g_bluecherVariant2SceneSteps,
};

void Bluecher_Ending_Init(Actor *self, void *scene);
void Bluecher_Ending_RunStep(Actor *self, void *scene);

/* 0x800F1FC4 */
ActorDataFunc g_bluecherEndingStates[] = {
    Bluecher_Ending_Init,
    Bluecher_Ending_RunStep,
    RemoveActorFromDataState,
};

/* 0x800F1F4C */
CollisionShape g_bluecherEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F1F58 */
CollisionCylinder g_bluecherEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F35D0 */
FaceCue g_bluecherSceneAnimation8To9EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F35D8 */
FaceCue g_bluecherSceneAnimation8To9MouthCues[10] = {
    { 0, 0, 0 },   { 30, 1, 0 },  { 90, 0, 0 },  { 108, 1, 0 }, { 188, 0, 0 },
    { 208, 1, 0 }, { 295, 0, 0 }, { 310, 1, 0 }, { 338, 0, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x800F3600 */
FaceCue g_bluecherSceneAnimation10To11EyeCues[3] = {
    { 0, 0, 0 },
    { 75, 3, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F360C */
FaceCue g_bluecherSceneAnimation10To11MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F364C */
FaceCue g_bluecherSceneWalkAnimation15To16EyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F3654 */
FaceCue g_bluecherSceneWalkAnimation15To16MouthCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

void Bluecher_InitSceneActor(Actor *self);

/* 0x800F33A0 */
ActorFunc g_bluecherAfterForbiddenIslandStates[] = {
    Bluecher_InitSceneActor,
    Bluecher_RunSceneStepAndAnimate,
    RemoveActorState,
};

/* 0x800F629C */
SceneActorData *g_bluecherMotion = 0;

void Bluecher_SulphurBottom_WalkInAndTalk(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_TalkOnCues(Actor *self, EventScene *scene);
void Bluecher_SulphurBottom_StepInAndTalk(Actor *self, EventScene *scene);

/* 0x800F9098 */
ActorSceneFunc g_bluecherSulphurBottomVariants[] = {
    Bluecher_SulphurBottom_WalkInAndTalk,
    Bluecher_SulphurBottom_TalkOnCues,
    Bluecher_SulphurBottom_StepInAndTalk,
};

void Bluecher_Ending_AnimateFaceOnCues(struct Actor *self, EventScene *scene);
void Bluecher_Ending_PlayMotion1(Actor *self, EventScene *scene);

/* 0x800F1FD0 */
ActorSceneFunc g_bluecherEndingSteps[] = {
    DoNothing,
    Bluecher_Ending_AnimateFaceOnCues,
    Bluecher_Ending_PlayMotion1,
};

/* 0x800F33E8 */
FaceStep g_bluecherInitSceneActorEyeAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F33EC */
FaceStep g_bluecherInitSceneActorEyeAnimation1[4] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F33FC */
FaceStep g_bluecherInitSceneActorEyeAnimation2[4] = {
    FACE_SHOW(0, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW(1, 3),
    FACE_SHOW_STOP(3, 1),
};

/* 0x800F340C */
FaceStep g_bluecherInitSceneActorEyeAnimation3[7] = {
    FACE_SHOW(0, 2), FACE_SHOW(2, 2), FACE_SHOW(3, 2),      FACE_SHOW(4, 25),
    FACE_SHOW(2, 2), FACE_SHOW(1, 2), FACE_SHOW_STOP(0, 2),
};

/* 0x800F3428 */
FaceStep g_bluecherInitSceneActorEyeAnimation4[1] = {
    FACE_SHOW_STOP(5, 1),
};

/* 0x800F342C */
FaceStep g_bluecherInitSceneActorEyeAnimation5[4] = {
    FACE_SHOW(5, 3),
    FACE_SHOW(7, 3),
    FACE_SHOW(6, 3),
    FACE_SHOW_STOP(5, 3),
};

/* 0x800F343C */
FaceStep g_bluecherInitSceneActorEyeAnimation6[1] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3440 */
FaceStep g_bluecherInitSceneActorEyeAnimation7[1] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F3444 */
FaceStep g_bluecherInitSceneActorEyeAnimation8[1] = {
    FACE_SHOW_STOP(14, 24),
};

/* 0x800F3448 */
FaceStep g_bluecherInitSceneActorEyeAnimation9[2] = {
    FACE_SHOW(3, 3),
    FACE_SHOW_STOP(4, 3),
};

/* 0x800F3450 */
FaceStep g_bluecherInitSceneActorEyeAnimation10[1] = {
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3454 */
FaceStep g_bluecherInitSceneActorEyeAnimation11[4] = {
    FACE_SHOW(8, 3),
    FACE_SHOW(10, 3),
    FACE_SHOW(9, 3),
    FACE_SHOW_STOP(8, 1),
};

/* 0x800F3464 */
FaceAnimation g_bluecherInitSceneActorEyeAnimations[] = {
    g_bluecherInitSceneActorEyeAnimation0,  g_bluecherInitSceneActorEyeAnimation1,
    g_bluecherInitSceneActorEyeAnimation2,  g_bluecherInitSceneActorEyeAnimation3,
    g_bluecherInitSceneActorEyeAnimation4,  g_bluecherInitSceneActorEyeAnimation5,
    g_bluecherInitSceneActorEyeAnimation6,  g_bluecherInitSceneActorEyeAnimation7,
    g_bluecherInitSceneActorEyeAnimation8,  g_bluecherInitSceneActorEyeAnimation9,
    g_bluecherInitSceneActorEyeAnimation10, g_bluecherInitSceneActorEyeAnimation11,
};

/* 0x800F3494 */
FaceStep g_bluecherInitSceneActorMouthAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F3498 */
FaceStep g_bluecherInitSceneActorMouthAnimation1[8] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F34B8 */
FaceStep g_bluecherInitSceneActorMouthAnimation2[3] = {
    FACE_SHOW(0, 1),
    FACE_SHOW(2, 15),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F34C4 */
FaceStep g_bluecherInitSceneActorMouthAnimation3[4] = {
    FACE_SHOW(2, 2),
    FACE_SHOW(0, 6),
    FACE_SHOW(2, 2),
    FACE_SHOW_STOP(0, 6),
};

/* 0x800F34D4 */
FaceStep g_bluecherInitSceneActorMouthAnimation4[1] = {
    FACE_SHOW_STOP(14, 24),
};

/* 0x800F34D8 */
FaceStep g_bluecherInitSceneActorMouthAnimation5[8] = {
    FACE_SHOW(1, 3), FACE_SHOW(0, 3), FACE_SHOW(3, 3), FACE_SHOW(0, 3),
    FACE_SHOW(1, 3), FACE_SHOW(3, 3), FACE_SHOW(1, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800F34F8 */
FaceStep g_bluecherInitSceneActorMouthAnimation6[8] = {
    FACE_SHOW(7, 3), FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW(5, 3),
    FACE_SHOW(7, 3), FACE_SHOW(6, 3), FACE_SHOW(7, 3), FACE_SHOW_LOOP(5, 3),
};

/* 0x800F3518 */
FaceStep g_bluecherInitSceneActorMouthAnimation7[8] = {
    FACE_SHOW(13, 3), FACE_SHOW(11, 3), FACE_SHOW(12, 3), FACE_SHOW(11, 3),
    FACE_SHOW(13, 3), FACE_SHOW(12, 3), FACE_SHOW(13, 3), FACE_SHOW_LOOP(11, 3),
};

/* 0x800F3538 */
FaceStep g_bluecherInitSceneActorMouthAnimation8[8] = {
    FACE_SHOW(10, 3), FACE_SHOW(8, 3), FACE_SHOW(9, 3),  FACE_SHOW(8, 3),
    FACE_SHOW(10, 3), FACE_SHOW(9, 3), FACE_SHOW(10, 3), FACE_SHOW_LOOP(8, 3),
};

/* 0x800F3558 */
FaceStep g_bluecherInitSceneActorMouthAnimation9[1] = {
    FACE_SHOW_STOP(11, 1),
};

/* 0x800F355C */
FaceAnimation g_bluecherInitSceneActorMouthAnimations[] = {
    g_bluecherInitSceneActorMouthAnimation0, g_bluecherInitSceneActorMouthAnimation1,
    g_bluecherInitSceneActorMouthAnimation2, g_bluecherInitSceneActorMouthAnimation3,
    g_bluecherInitSceneActorMouthAnimation4, g_bluecherInitSceneActorMouthAnimation5,
    g_bluecherInitSceneActorMouthAnimation6, g_bluecherInitSceneActorMouthAnimation7,
    g_bluecherInitSceneActorMouthAnimation8, g_bluecherInitSceneActorMouthAnimation9,
};

void Bluecher_SulphurBottomScene_Variant0(Actor *self, EventScene *scene);
void Bluecher_SulphurBottomScene_Variant1(Actor *self, EventScene *scene);
void Bluecher_SulphurBottomScene_Variant2(Actor *self, EventScene *scene);
void Bluecher_SulphurBottomScene_Variant3(Actor *self, EventScene *scene);

/* 0x800F5330 */
ActorSceneFunc g_bluecherSulphurBottomSceneVariants[] = {
    Bluecher_SulphurBottomScene_Variant0,
    Bluecher_SulphurBottomScene_Variant1,
    Bluecher_SulphurBottomScene_Variant2,
    Bluecher_SulphurBottomScene_Variant3,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_bluecher_data[] = {
    {"DAT/ST1CT.BIN", &g_bluecherMotion, sizeof(g_bluecherMotion)},
    {0},
};
