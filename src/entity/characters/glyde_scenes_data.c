#include "bola_calls.h"
#include "glyde_nino_roof.h"
#include "state_tables.h"
#include "teisel_train_scenes.h"
#include "game_functions.h"
#include "collision_shape.h"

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_glyde_scenes_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockStates, sizeof(g_glydeFlyingShipDockStates)},
    {"DAT/ST1703T.BIN", (void *)&g_glydeFlyingShipDockVariants, sizeof(g_glydeFlyingShipDockVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockStates, sizeof(g_glydeFlyingShipDockStates)},
    {"DAT/ST1704T.BIN", (void *)&g_glydeFlyingShipDockVariants, sizeof(g_glydeFlyingShipDockVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockStates, sizeof(g_glydeFlyingShipDockStates)},
    {"DAT/ST1706T.BIN", (void *)&g_glydeFlyingShipDockVariants, sizeof(g_glydeFlyingShipDockVariants)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockStates, sizeof(g_glydeFlyingShipDockStates)},
    {"DAT/ST17T.BIN", (void *)&g_glydeFlyingShipDockVariants, sizeof(g_glydeFlyingShipDockVariants)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeNinoRoofVariants, sizeof(g_glydeNinoRoofVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeNinoRoofVariants, sizeof(g_glydeNinoRoofVariants)},
    {"DAT/ST18T.BIN", (void *)&g_glydeNinoRoofVariants, sizeof(g_glydeNinoRoofVariants)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesActions, sizeof(g_glydeTrainScenesActions)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesCollisionShape, sizeof(g_glydeTrainScenesCollisionShape)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesStates, sizeof(g_glydeTrainScenesStates)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1Actions, sizeof(g_glydeTrainScenesVariant1Actions)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1CollisionShape, sizeof(g_glydeTrainScenesVariant1CollisionShape)},
    {"DAT/ST5301T.BIN", (void *)&g_glydeTrainScenesVariant1States, sizeof(g_glydeTrainScenesVariant1States)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesActions, sizeof(g_glydeTrainScenesActions)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesCollisionShape, sizeof(g_glydeTrainScenesCollisionShape)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesStates, sizeof(g_glydeTrainScenesStates)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1Actions, sizeof(g_glydeTrainScenesVariant1Actions)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1CollisionShape, sizeof(g_glydeTrainScenesVariant1CollisionShape)},
    {"DAT/ST5302T.BIN", (void *)&g_glydeTrainScenesVariant1States, sizeof(g_glydeTrainScenesVariant1States)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesActions, sizeof(g_glydeTrainScenesActions)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesCollisionShape, sizeof(g_glydeTrainScenesCollisionShape)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesStates, sizeof(g_glydeTrainScenesStates)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1Actions, sizeof(g_glydeTrainScenesVariant1Actions)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1CollisionShape, sizeof(g_glydeTrainScenesVariant1CollisionShape)},
    {"DAT/ST53T.BIN", (void *)&g_glydeTrainScenesVariant1States, sizeof(g_glydeTrainScenesVariant1States)},
    {0},
};
