#include "barrell_scene.h"
#include "collision_shape.h"
#include "entity_helpers.h"
#include "face_animation.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "teisel_kimotoma.h"
#include "teisel_sulphur_bottom.h"
#include "teisel_train_scenes.h"
#include "tron_story.h"

void Teisel_Kimotoma_Init(Actor *self);
void Teisel_Kimotoma_RunVariant(Actor *self);

/* 0x80100CAC in DAT/ST3C01T.BIN */
ActorFunc g_teiselKimotomaStates[] = {
    Teisel_Kimotoma_Init,
    Teisel_Kimotoma_RunVariant,
};

void Teisel_TrainScenes_Variant2_Init(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_Variant2_TalkOnCue0(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_Variant2_TalkOnCue1(Actor *self, void *track, EventScene *scene);
void Teisel_SulphurBottom_Init(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkAfterVoiceStarts(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkAfterCue1(Actor *self, EventScene *scene);

/* 0x800EEC24 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_teiselTrainScenesVariant2States[] = {
    Teisel_TrainScenes_Variant2_Init,
    Teisel_RunQueuedAction,
};

/* 0x800EEC2C in DAT/ST5301T.BIN */
ActorDataSceneFunc g_teiselTrainScenesVariant2Actions[] = {
    Teisel_TrainScenes_Variant2_TalkOnCue0,
    Teisel_TrainScenes_Variant2_TalkOnCue1,
    0,
};

/* 0x800F96CC */
Handler g_teiselSulphurBottomStates[] = {
    Teisel_SulphurBottom_Init,
    Teisel_SulphurBottom_RunVariant,
    RemoveActorState,
};

/* 0x80100CC8 in DAT/ST3C01T.BIN */
ActorSceneFunc g_teiselKimotomaBlitzkriegDefeatedSceneSteps[] = {
    Teisel_Kimotoma_TalkAfterVoiceStarts,
    Teisel_Kimotoma_TalkAfterCue1,
};

void Teisel_TrainScenes_Variant1_TalkOnCue0(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_Variant1_TalkOnCue2(Actor *self, void *track, EventScene *scene);

/* 0x800EEBB4 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_teiselTrainScenesVariant1Actions[] = {
    Teisel_TrainScenes_Variant1_TalkOnCue0,
    0,
    Teisel_TrainScenes_Variant1_TalkOnCue2,
};

void Teisel_TrainScenes_Init(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_Variant1_Init(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_Variant1_RunAction(Actor *self, void *track, EventScene *scene);

/* 0x800EEB04 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_teiselTrainScenesStates[] = {
    Teisel_TrainScenes_Init,
    Teisel_TrainScenes_RunAction,
};

/* 0x800EEBAC in DAT/ST5301T.BIN */
ActorDataSceneFunc g_teiselTrainScenesVariant1States[] = {
    Teisel_TrainScenes_Variant1_Init,
    Teisel_TrainScenes_Variant1_RunAction,
};

/* 0x800EEA60 */
FaceStep g_teiselTrainScenesEyeAnimation0[] = {
    FACE_SHOW(0, 2),
    FACE_SHOW(2, 2),
    FACE_SHOW(1, 2),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800EEA70 */
FaceAnimation g_teiselTrainScenesEyeAnimations[] = {
    /* 0 */ g_teiselTrainScenesEyeAnimation0,
};

/* 0x800EEA74 */
FaceStep g_teiselTrainScenesMouthAnimation0[] = {
    FACE_SHOW(17, 3), FACE_SHOW(0, 3),  FACE_SHOW(16, 3), FACE_SHOW(0, 3),
    FACE_SHOW(17, 3), FACE_SHOW(16, 3), FACE_SHOW(17, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x800EEA94 */
FaceStep g_teiselTrainScenesMouthAnimation1[] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x800EEAB4 */
FaceStep g_teiselTrainScenesMouthAnimation2[] = {
    FACE_SHOW(5, 3), FACE_SHOW(6, 3), FACE_SHOW(4, 3), FACE_SHOW(6, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(6, 3),
};

/* 0x800EEAD4 */
FaceStep g_teiselTrainScenesMouthAnimation3[] = {
    FACE_SHOW(15, 3), FACE_SHOW(13, 3), FACE_SHOW(14, 3), FACE_SHOW(13, 3),
    FACE_SHOW(15, 3), FACE_SHOW(14, 3), FACE_SHOW(15, 3), FACE_SHOW_LOOP(13, 3),
};

/* 0x800EEAF4 */
FaceAnimation g_teiselTrainScenesMouthAnimations[] = {
    g_teiselTrainScenesMouthAnimation0,
    g_teiselTrainScenesMouthAnimation1,
    g_teiselTrainScenesMouthAnimation2,
    g_teiselTrainScenesMouthAnimation3,
};

void Teisel_TrainScenes_TalkOnCue6(Actor *self, void *track, EventScene *scene);
void Teisel_TrainScenes_TalkOnCue8(Actor *self, void *track, EventScene *scene);

/* 0x800EEB0C */
ActorDataSceneFunc g_teiselTrainScenesActions[] = {
    0, 0, 0, 0, 0, 0, Teisel_TrainScenes_TalkOnCue6, 0, Teisel_TrainScenes_TalkOnCue8,
};

/* 0x800EEBC0 */
CollisionShape g_teiselTrainScenesVariant2CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800F2110 */
FaceCue g_teiselEndingTalkMouthCues[5] = {
    { 350, 1, 0 }, { 28, 0, 0 }, { FACE_CUES_END, 0, 0 }, { 28, 0, 0 }, { FACE_CUES_END, 0, 0 },
};

/* 0x80100BB0 */
CollisionShape g_teiselKimotomaCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F20A4 */
CollisionShape g_teiselEndingCollisionShape = { 0, 0, 0, 0, 0, 0 };

/* 0x800F20B0 */
CollisionCylinder g_teiselEndingExtraCollisionShapes[1] = {
    { 0, 0, 0, 0, 0, 0 },
};

void Teisel_Ending_StartAnimationWhenSignaled(Actor *self);
void Teisel_Ending_TalkFromFrame40(Actor *self);
void Teisel_Ending_TalkUntilAnimationEnds(Actor *self);
void Teisel_SulphurBottom_ApplyCues(Actor *self, EventScene *scene);
void Teisel_ApplyMotionCues(Actor *self, EventScene *scene);

/* 0x800F2130 */
Handler g_teiselEndingSteps[] = {
    Teisel_Ending_StartAnimationWhenSignaled,
    Teisel_Ending_TalkFromFrame40,
    Teisel_Ending_TalkUntilAnimationEnds,
};

/* 0x800F96D8 */
ActorSceneFunc g_teiselSulphurBottomVariants[] = {
    Teisel_SulphurBottom_ApplyCues,
    Teisel_ApplyMotionCues,
};

void Teisel_Kimotoma_WaitForCue1(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkUntilCue2(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkUntilCue3(Actor *self, EventScene *scene);
void Teisel_Kimotoma_TalkUntilCue4(Actor *self, EventScene *scene);

/* 0x80100CB4 */
ActorSceneFunc g_teiselKimotomaRuinGateSceneSteps[] = {
    Teisel_Kimotoma_WaitForCue1,
    Teisel_Kimotoma_TalkUntilCue2,
    Teisel_Kimotoma_TalkUntilCue3,
    Teisel_Kimotoma_TalkUntilCue4,
    DoNothing,
};

void Teisel_Ending_Init(Actor *self, void *scene);
void Teisel_Ending_RunStep(Actor *self, void *context);

/* 0x800F2124 */
Handler g_teiselEndingStates[] = {
    Teisel_Ending_Init,
    Teisel_Ending_RunStep,
    RemoveActorState,
};
