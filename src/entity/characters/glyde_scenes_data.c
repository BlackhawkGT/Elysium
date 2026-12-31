#include "bola_calls.h"
#include "collision_shape.h"
#include "game_functions.h"
#include "glyde_nino_roof.h"
#include "state_tables.h"
#include "teisel_train_scenes.h"

void Glyde_TrainScenes_RunAction(Actor *self, void *motion, EventScene *scene);
void Glyde_TrainScenes_Init(Actor *self, void *motion, EventScene *scene);
void Glyde_TrainScenes_Variant1_Init(Actor *self, void *motion, EventScene *scene);
void Glyde_TrainScenes_Variant1_RunAction(Actor *self, void *track, EventScene *scene);
void Glyde_TrainScenes_Variant1_TalkOnCue1(Actor *self, void *motion, EventScene *scene);
void Glyde_FlyingShipDock_Init(Actor *self);
void Glyde_NinoRoof_Variant0_Talk(Actor *self);
void Glyde_NinoRoof_Variant1_TalkAndSwapPart(Actor *self);
void Glyde_NinoRoof_Variant2_ChangeMouth(Actor *self);
void Glyde_FlyingShipDock_RunVariant(Actor *self);

/* 0x800EE9C4 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_glydeTrainScenesStates[] = {
    Glyde_TrainScenes_Init,
    Glyde_TrainScenes_RunAction,
};

/* 0x800EEA40 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_glydeTrainScenesVariant1States[] = {
    Glyde_TrainScenes_Variant1_Init,
    Glyde_TrainScenes_Variant1_RunAction,
};

/* 0x800EEA48 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_glydeTrainScenesVariant1Actions[] = {
    0,
    Glyde_TrainScenes_Variant1_TalkOnCue1,
    0,
};

/* 0x801072A0 in DAT/ST1703T.BIN */
ActorFunc g_glydeFlyingShipDockStates[] = {
    Glyde_FlyingShipDock_Init,
    Glyde_FlyingShipDock_RunVariant,
};

/* 0x8010774C in DAT/ST1802T.BIN */
ActorFunc g_glydeNinoRoofVariants[] = {
    Glyde_NinoRoof_Variant0_Talk,
    Glyde_NinoRoof_Variant1_TalkAndSwapPart,
    Glyde_NinoRoof_Variant2_ChangeMouth,
};

void Glyde_FlyingShipDock_TalkOnCueTimes(Actor *self);

/* 0x801072A8 in DAT/ST1703T.BIN */
ActorFunc g_glydeFlyingShipDockVariants[] = {
    Glyde_FlyingShipDock_TalkOnCueTimes,
    DoNothing,
};

void Glyde_TrainScenes_TalkOnCue7(Actor *self, void *motion, EventScene *scene);

/* 0x800EE9CC */
ActorDataSceneFunc g_glydeTrainScenesActions[] = {
    0, 0, 0, 0, 0, 0, 0, Glyde_TrainScenes_TalkOnCue7, 0,
};

/* 0x800EE980 */
CollisionShape g_glydeTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800EE9F0 */
CollisionShape g_glydeTrainScenesVariant1CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x8010723C */
FaceStep g_glydeFlyingShipDockEyeAnimation0[1] = {
    FACE_SHOW_STOP(1, 3),
};

/* 0x80107240 */
FaceStep g_glydeFlyingShipDockMouthAnimation0[1] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80107244 */
FaceStep g_glydeFlyingShipDockMouthAnimation1[8] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x80107264 */
FaceStep g_glydeFlyingShipDockEyeAnimation1[2] = {
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(3, 3),
};

/* 0x8010726C */
FaceStep g_glydeFlyingShipDockMouthAnimation2[8] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x8010728C */
FaceAnimation g_glydeFlyingShipDockEyeAnimations[2] = {
    g_glydeFlyingShipDockEyeAnimation0,
    g_glydeFlyingShipDockEyeAnimation1,
};

/* 0x80107294 */
FaceAnimation g_glydeFlyingShipDockMouthAnimations[3] = {
    g_glydeFlyingShipDockMouthAnimation0,
    g_glydeFlyingShipDockMouthAnimation1,
    g_glydeFlyingShipDockMouthAnimation2,
};
