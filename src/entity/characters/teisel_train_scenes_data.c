#include "state_tables.h"
#include "teisel_kimotoma.h"
#include "barrell_scene.h"
#include "entity_helpers.h"
#include "handler_tables.h"
#include "tron_story.h"
#include "teisel_sulphur_bottom.h"
#include "teisel_train_scenes.h"
#include "face_animation.h"
#include "collision_shape.h"

void Townsperson_KimotomaE_AnimateByCueTime(Actor *self, EventScene *scene);
void Townsperson_KimotomaE_HideAndWaitForCue(Actor *self, EventScene *scene);
void Townsperson_LeapWithPartner(Actor *self, EventScene *scene);

/* 0x800FE28C */
ActorSceneFunc g_townspersonKimotomaESteps[] = {
    Townsperson_KimotomaE_AnimateByCueTime,
    Townsperson_KimotomaE_HideAndWaitForCue,
    Townsperson_LeapWithPartner,
};

void Teisel_Kimotoma_Init(Actor *self);
void Teisel_Kimotoma_RunVariant(Actor *self);

/* 0x800F200C */
ActorSceneFunc g_barrellEndingSteps[] = {
    Barrell_Ending_CloseMouth,
    Barrell_Ending_TalkOnCues,
};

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_teisel_train_scenes_data[] = {
    {"DAT/ST3BT.BIN", (void *)&g_townspersonKimotomaESteps, sizeof(g_townspersonKimotomaESteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaBlitzkriegDefeatedSceneSteps, sizeof(g_teiselKimotomaBlitzkriegDefeatedSceneSteps)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaCollisionShape, sizeof(g_teiselKimotomaCollisionShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_teiselKimotomaStates, sizeof(g_teiselKimotomaStates)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaBlitzkriegDefeatedSceneSteps, sizeof(g_teiselKimotomaBlitzkriegDefeatedSceneSteps)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaCollisionShape, sizeof(g_teiselKimotomaCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_teiselKimotomaStates, sizeof(g_teiselKimotomaStates)},
    {"DAT/ST4BT.BIN", (void *)&g_teiselSulphurBottomStates, sizeof(g_teiselSulphurBottomStates)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesActions, sizeof(g_teiselTrainScenesActions)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesEyeAnimation0, sizeof(g_teiselTrainScenesEyeAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesEyeAnimations, sizeof(g_teiselTrainScenesEyeAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesMouthAnimation0, sizeof(g_teiselTrainScenesMouthAnimation0)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesMouthAnimation1, sizeof(g_teiselTrainScenesMouthAnimation1)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesMouthAnimation2, sizeof(g_teiselTrainScenesMouthAnimation2)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesMouthAnimation3, sizeof(g_teiselTrainScenesMouthAnimation3)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesMouthAnimations, sizeof(g_teiselTrainScenesMouthAnimations)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesStates, sizeof(g_teiselTrainScenesStates)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1Actions, sizeof(g_teiselTrainScenesVariant1Actions)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant1States, sizeof(g_teiselTrainScenesVariant1States)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2Actions, sizeof(g_teiselTrainScenesVariant2Actions)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2CollisionShape, sizeof(g_teiselTrainScenesVariant2CollisionShape)},
    {"DAT/ST5301T.BIN", (void *)&g_teiselTrainScenesVariant2States, sizeof(g_teiselTrainScenesVariant2States)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesActions, sizeof(g_teiselTrainScenesActions)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesEyeAnimation0, sizeof(g_teiselTrainScenesEyeAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesEyeAnimations, sizeof(g_teiselTrainScenesEyeAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesMouthAnimation0, sizeof(g_teiselTrainScenesMouthAnimation0)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesMouthAnimation1, sizeof(g_teiselTrainScenesMouthAnimation1)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesMouthAnimation2, sizeof(g_teiselTrainScenesMouthAnimation2)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesMouthAnimation3, sizeof(g_teiselTrainScenesMouthAnimation3)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesMouthAnimations, sizeof(g_teiselTrainScenesMouthAnimations)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesStates, sizeof(g_teiselTrainScenesStates)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1Actions, sizeof(g_teiselTrainScenesVariant1Actions)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant1States, sizeof(g_teiselTrainScenesVariant1States)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2Actions, sizeof(g_teiselTrainScenesVariant2Actions)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2CollisionShape, sizeof(g_teiselTrainScenesVariant2CollisionShape)},
    {"DAT/ST5302T.BIN", (void *)&g_teiselTrainScenesVariant2States, sizeof(g_teiselTrainScenesVariant2States)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesActions, sizeof(g_teiselTrainScenesActions)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesEyeAnimation0, sizeof(g_teiselTrainScenesEyeAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesEyeAnimations, sizeof(g_teiselTrainScenesEyeAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesMouthAnimation0, sizeof(g_teiselTrainScenesMouthAnimation0)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesMouthAnimation1, sizeof(g_teiselTrainScenesMouthAnimation1)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesMouthAnimation2, sizeof(g_teiselTrainScenesMouthAnimation2)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesMouthAnimation3, sizeof(g_teiselTrainScenesMouthAnimation3)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesMouthAnimations, sizeof(g_teiselTrainScenesMouthAnimations)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesStates, sizeof(g_teiselTrainScenesStates)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1Actions, sizeof(g_teiselTrainScenesVariant1Actions)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant1States, sizeof(g_teiselTrainScenesVariant1States)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2Actions, sizeof(g_teiselTrainScenesVariant2Actions)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2CollisionShape, sizeof(g_teiselTrainScenesVariant2CollisionShape)},
    {"DAT/ST53T.BIN", (void *)&g_teiselTrainScenesVariant2States, sizeof(g_teiselTrainScenesVariant2States)},
    {"DAT/ST54T.BIN", (void *)&g_barrellEndingSteps, sizeof(g_barrellEndingSteps)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingCollisionShape, sizeof(g_teiselEndingCollisionShape)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingExtraCollisionShapes, sizeof(g_teiselEndingExtraCollisionShapes)},
    {"DAT/ST54T.BIN", (void *)&g_teiselEndingTalkMouthCues, sizeof(g_teiselEndingTalkMouthCues)},
    {0},
};
