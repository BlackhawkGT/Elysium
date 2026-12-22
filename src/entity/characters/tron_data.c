#include "callback_adapters.h"
#include "collision_shape.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "tron_story.h"

void Tron_TrainScenes_Variant2_RunAction(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_RunAction(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Init(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_RunAction(Actor *self, SceneActorData *track, EventScene *scene);

/* 0x800FA0D4 in DAT/ST2502T.BIN */
SceneActorFunc g_tronPokteStates[] = {
    Tron_Pokte_Init,
    Tron_Pokte_RunAction,
};

void Tron_TrainScenes_Variant1_Init(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Ending_Init(Actor *self, void *scene);
void Tron_Ending_RunStep(Actor *self, void *scene);
void Tron_SulphurBottom_Init(Actor *self, EventScene *scene);
void Tron_SulphurBottom_RunVariant(Actor *self, EventScene *scene);
void Tron_Pokte_Variant1_Init(Actor *self, SceneActorData *track, EventScene *scene);

/* 0x800EE874 in DAT/ST5301T.BIN */
SceneActorFunc g_tronTrainScenesVariant1States[] = {
    Tron_TrainScenes_Variant1_Init,
    Tron_TrainScenes_Variant1_RunAction,
};

/* 0x800F1EB0 */
ActorDataFunc g_tronEndingStates[] = {
    Tron_Ending_Init,
    Tron_Ending_RunStep,
    RemoveActorFromDataState,
};

/* 0x800F8F38 */
Handler g_tronSulphurBottomStates[] = {
    Tron_SulphurBottom_Init,
    Tron_SulphurBottom_RunVariant,
    RemoveActorState,
};

/* 0x800FA160 in DAT/ST2502T.BIN */
SceneActorFunc g_tronPokteVariant1States[] = {
    Tron_Pokte_Variant1_Init,
    Tron_Pokte_Variant1_RunAction,
};

void Tron_TrainScenes_Init(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_TalkOnCue6(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_TalkOnCue8(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_Variant1_TalkOnCue0(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_Variant1_TalkOnCue2(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_TalkOnCue0(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_TalkOnCue4(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_TalkOnCue6(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_TalkOnCue9(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_TalkOnCue14(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_TumbleAndLandOnCue1(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_SetPoseOnCue2(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_KickUpDustOnCue3(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_TalkKickingUpDustOnCue4(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_WalkOnCue5(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_WalkAndStopOnCue6(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_Pokte_Variant1_TalkOnCue7(Actor *self, SceneActorData *track, EventScene *scene);

/* 0x800EE7E0 in DAT/ST5302T.BIN */
SceneActorFunc g_tronTrainScenesStates[] = {
    Tron_TrainScenes_Init,
    Tron_TrainScenes_RunAction,
};

/* 0x800EE7E8 */
SceneActorFunc g_tronTrainScenesActions[] = {
    0, 0, 0, 0, 0, 0, Tron_TrainScenes_TalkOnCue6, 0, Tron_TrainScenes_TalkOnCue8,
};

/* 0x800EE87C in DAT/ST5301T.BIN */
SceneActorFunc g_tronTrainScenesVariant1Actions[] = {
    Tron_TrainScenes_Variant1_TalkOnCue0,
    0,
    Tron_TrainScenes_Variant1_TalkOnCue2,
};

/* 0x800FA0DC in DAT/ST2502T.BIN */
SceneActorFunc g_tronPokteActions[] = {
    Tron_Pokte_TalkOnCue0,
    0,
    0,
    0,
    Tron_Pokte_TalkOnCue4,
    0,
    Tron_Pokte_TalkOnCue6,
    0,
    0,
    Tron_Pokte_TalkOnCue9,
    0,
    0,
    0,
    0,
    Tron_Pokte_TalkOnCue14,
};

/* 0x800FA168 in DAT/ST2502T.BIN */
SceneActorFunc g_tronPokteVariant1Actions[] = {
    0,
    Tron_Pokte_Variant1_TumbleAndLandOnCue1,
    Tron_Pokte_Variant1_SetPoseOnCue2,
    Tron_Pokte_Variant1_KickUpDustOnCue3,
    Tron_Pokte_Variant1_TalkKickingUpDustOnCue4,
    Tron_Pokte_Variant1_WalkOnCue5,
    Tron_Pokte_Variant1_WalkAndStopOnCue6,
    Tron_Pokte_Variant1_TalkOnCue7,
    0,
    0,
    0,
    0,
};

void Tron_TrainScenes_Variant2_Init(Actor *self, SceneActorData *track, EventScene *scene);

/* 0x800EE8CC in DAT/ST5301T.BIN */
SceneActorFunc g_tronTrainScenesVariant2States[] = {
    Tron_TrainScenes_Variant2_Init,
    Tron_TrainScenes_Variant2_RunAction,
};

void Tron_TrainScenes_Variant2_TalkOnCue0(Actor *self, SceneActorData *track, EventScene *scene);
void DoNothing();

/* 0x800EE8D4 */
SceneActorFunc g_tronTrainScenesVariant2Actions[] = {
    Tron_TrainScenes_Variant2_TalkOnCue0,
    DoNothing,
    0,
};

/* 0x800EE8A8 */
FaceStep g_tronTrainScenesVariant2MouthAnimation0[] = {
    FACE_SHOW(3, 3), FACE_SHOW(0, 3), FACE_SHOW(5, 3), FACE_SHOW(0, 3),
    FACE_SHOW(3, 3), FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800EE8C8 */
FaceAnimation g_tronTrainScenesVariant2MouthAnimations[] = {
    g_tronTrainScenesVariant2MouthAnimation0,
};

/* 0x800F1D00 */
CollisionShape g_tronEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F1D0C */
CollisionCylinder g_tronEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

/* 0x800F1E3C */
FaceCue g_tronEndingMotion2EyeCues[2] = {
    { 10, 5, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E70 */
FaceCue g_tronEndingMotion2MouthCues[3] = {
    { 10, 3, 0 },
    { 90, 0, 0 },
    { FACE_CUES_END, 0, 0 },
};

/* 0x800FA118 */
CollisionShape g_tronPokteVariant1CollisionShape = { -32, 32, -192, 0, -32, 32 };

void Tron_SulphurBottom_Variant0_PlayCueMotions(Actor *self, EventScene *scene);
void Tron_SulphurBottom_Variant1_PlayCueMotions(Actor *self, EventScene *scene);

/* 0x800F8F44 in DAT/ST4BT.BIN */
ActorSceneFunc g_tronSulphurBottomCueScripts[] = {
    Tron_SulphurBottom_Variant0_PlayCueMotions,
    Tron_SulphurBottom_Variant1_PlayCueMotions,
};

void Tron_Ending_PlayMotion1(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion2(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion3(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion4(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion5(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion6(Actor *self, EventScene *scene);
void Tron_Ending_PlayMotion7(Actor *self, EventScene *scene);

/* 0x800F1EBC */
ActorSceneFunc g_tronEndingSteps[] = {
    DoNothing,
    Tron_Ending_PlayMotion1,
    Tron_Ending_PlayMotion2,
    Tron_Ending_PlayMotion3,
    Tron_Ending_PlayMotion4,
    Tron_Ending_PlayMotion5,
    Tron_Ending_PlayMotion6,
    Tron_Ending_PlayMotion7,
};
