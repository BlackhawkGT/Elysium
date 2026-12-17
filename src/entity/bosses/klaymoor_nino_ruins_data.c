#include "state_tables.h"
#include "tron_story.h"
#include "game_functions.h"
#include "game_globals.h"
#include "klaymoor.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Klaymoor_TrainScenes_Init(Actor *self, void *data, EventScene *scene);
void Klaymoor_Pokte_WalkInOnActorTime(Actor *self);
void Klaymoor_Pokte_AnimateOnCue1(Actor *self);
void Klaymoor_Pokte_TurnOnCue3(Actor *self);
void Klaymoor_Pokte_TurnAndLeaveOnCue4(Actor *self);
void Klaymoor_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene);

/* 0x800EE954 in DAT/ST5301T.BIN */
ActorDataSceneFunc g_klaymoorTrainScenesStates[] = {
    Klaymoor_TrainScenes_Init,
    Klaymoor_TrainScenes_RunAction,
};

/* 0x800F4614 */
ActorFunc g_klaymoorPokteSceneSteps[] = {
    Klaymoor_Pokte_WalkInOnActorTime,
    Klaymoor_Pokte_AnimateOnCue1,
    Klaymoor_Pokte_TurnOnCue3,
    Klaymoor_Pokte_TurnAndLeaveOnCue4,
};

void Klaymoor_NinoRuins_Init(Actor *self);
void Klaymoor_NinoRuins_Fight(Actor *self);
void Klaymoor_NinoRuins_SetDefeatedFlag(Actor *self);
void Klaymoor_NinoRuins_ChooseAttack(Actor *self);
void Klaymoor_NinoRuins_FireBulletVolleys(Actor *self);
void Klaymoor_NinoRuins_FireElectricShots(Actor *self);
void Klaymoor_NinoRuins_FireWave(Actor *self);
void Klaymoor_NinoRuins_FireDriftingShots(Actor *self);
void Klaymoor_NinoRuins_SignalProjectiles(Actor *self);
void Klaymoor_NinoRuins_SweepTwinBeams(Actor *self);
void Klaymoor_NinoRuins_Variant4_Init(Actor *self, KlaymoorVariant4Data *data);
void Klaymoor_NinoRuins_Variant4_SparkFromParts(Actor *self, KlaymoorVariant4Data *data);
void Klaymoor_NinoRuins_ShadePartsWithRings(Actor *self, KlaymoorVariant4Data *data);

/* 0x800FA0AC in DAT/ST3501T.BIN */
ActorFunc g_klaymoorNinoRuinsStates[] = {
    Klaymoor_NinoRuins_Init,
    Klaymoor_NinoRuins_Fight,
    Klaymoor_NinoRuins_SetDefeatedFlag,
    DoNothing,
};

/* 0x800FA0BC in DAT/ST3501T.BIN */
ActorFunc g_klaymoorNinoRuinsSteps[] = {
    Klaymoor_NinoRuins_ChooseAttack,      Klaymoor_NinoRuins_FireBulletVolleys, Klaymoor_NinoRuins_FireElectricShots,
    Klaymoor_NinoRuins_FireElectricShots, Klaymoor_NinoRuins_FireWave,          Klaymoor_NinoRuins_FireDriftingShots,
    Klaymoor_NinoRuins_SignalProjectiles, Klaymoor_NinoRuins_SweepTwinBeams,
};

/* 0x800FA16C in DAT/ST3501T.BIN */
void (*g_klaymoorNinoRuinsVariant4States[])(Actor *self, KlaymoorVariant4Data *data) = {
    Klaymoor_NinoRuins_Variant4_Init,
    Klaymoor_NinoRuins_Variant4_SparkFromParts,
    Klaymoor_NinoRuins_ShadePartsWithRings,
};

void Klaymoor_TrainScenes_WalkForward(Actor *self, void *data, EventScene *scene);
void Klaymoor_TrainScenes_WalkInAndTalk(Actor *self, void *data, EventScene *scene);
void Klaymoor_TrainScenes_TalkOnCue2(Actor *self, void *data, EventScene *scene);
void Klaymoor_TrainScenes_TalkOnCue4(Actor *self, void *data, EventScene *scene);
void Klaymoor_TrainScenes_TalkOnCue5(Actor *self, void *data, EventScene *scene);

/* 0x800EE95C in DAT/ST5301T.BIN */
ActorDataSceneFunc g_klaymoorTrainScenesActions[] = {
    Klaymoor_TrainScenes_WalkForward,
    Klaymoor_TrainScenes_WalkInAndTalk,
    Klaymoor_TrainScenes_TalkOnCue2,
    DoNothing,
    Klaymoor_TrainScenes_TalkOnCue4,
    Klaymoor_TrainScenes_TalkOnCue5,
    0,
    0,
    0,
};

void Klaymoor_NinoRuins_Variant1_Init(Actor *self);
void Klaymoor_NinoRuins_Variant1_PlayAnimationForStep(Actor *self);
void Klaymoor_NinoRuins_Variant2_Init(Actor *self);
void Klaymoor_NinoRuins_Variant2_PlayAnimationForStep(Actor *self, uint16_t *sinkTimer);
void Klaymoor_NinoRuins_Variant2_Slide(Actor *self, short *sinkTimer);
void Klaymoor_NinoRuins_Variant3_Init(Actor *self);
void Klaymoor_NinoRuins_Variant3_FallAndLand(Actor *self);
void Klaymoor_NinoRuins_Variant3_PlayCuedAnimation(Actor *self);

/* 0x800FA124 in DAT/ST3501T.BIN */
ActorFunc g_klaymoorNinoRuinsVariant1States[] = {
    Klaymoor_NinoRuins_Variant1_Init,
    Klaymoor_NinoRuins_Variant1_PlayAnimationForStep,
};

/* 0x800FA12C in DAT/ST3501T.BIN */
Handler g_klaymoorNinoRuinsVariant2States[] = {
    Klaymoor_NinoRuins_Variant2_Init,
    Klaymoor_NinoRuins_Variant2_PlayAnimationForStep,
    Klaymoor_NinoRuins_Variant2_Slide,
};

/* 0x800FA144 in DAT/ST3501T.BIN */
ActorFunc g_klaymoorNinoRuinsVariant3States[] = {
    Klaymoor_NinoRuins_Variant3_Init,
    Klaymoor_NinoRuins_Variant3_FallAndLand,
    Klaymoor_NinoRuins_Variant3_PlayCuedAnimation,
};

/* 0x800EE948 */
CollisionShape g_klaymoorTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800FA09C */
uint16_t g_klaymoorAimTimes[8] = {
    30, 30, 30, 60, 60, 60, 90, 90,
};

/* 0x800FA0FC */
uint16_t g_klaymoorAimSounds[2] = {
    0x1f2,
    0x1f3,
};

/* 0x800FA100 */
CollisionShape g_klaymoorPathTestShape = { -12, 12, -128, 0, -12, 12 };

/* 0x800FA114 */
int16_t g_klaymoorLeadFactors[8] = {
    2, 4, 6, 8, 10, 12, 14, 16,
};

/* 0x800FA138 */
CollisionShape g_klaymoorNinoRuinsVariant3CollisionShape = { -48, 48, -96, 0, -48, 48 };

/* 0x800FA150 */
CollisionShape g_klaymoorNinoRuinsVariant4CollisionShape = { -48, 48, -96, 0, -48, 48 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_klaymoor_nino_ruins_data[] = {
    {"DAT/ST24T.BIN", (void *)&g_klaymoorPokteSceneSteps, sizeof(g_klaymoorPokteSceneSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorAimSounds, sizeof(g_klaymoorAimSounds)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorAimTimes, sizeof(g_klaymoorAimTimes)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorLeadFactors, sizeof(g_klaymoorLeadFactors)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorNinoRuinsStates, sizeof(g_klaymoorNinoRuinsStates)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorNinoRuinsSteps, sizeof(g_klaymoorNinoRuinsSteps)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorNinoRuinsVariant1States, sizeof(g_klaymoorNinoRuinsVariant1States)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorNinoRuinsVariant2States, sizeof(g_klaymoorNinoRuinsVariant2States)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorNinoRuinsVariant3CollisionShape, sizeof(g_klaymoorNinoRuinsVariant3CollisionShape)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorNinoRuinsVariant3States, sizeof(g_klaymoorNinoRuinsVariant3States)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorNinoRuinsVariant4CollisionShape, sizeof(g_klaymoorNinoRuinsVariant4CollisionShape)},
    {"DAT/ST3501T.BIN", (void *)&g_klaymoorPathTestShape, sizeof(g_klaymoorPathTestShape)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorAimSounds, sizeof(g_klaymoorAimSounds)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorAimTimes, sizeof(g_klaymoorAimTimes)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorLeadFactors, sizeof(g_klaymoorLeadFactors)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorNinoRuinsStates, sizeof(g_klaymoorNinoRuinsStates)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorNinoRuinsSteps, sizeof(g_klaymoorNinoRuinsSteps)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorNinoRuinsVariant1States, sizeof(g_klaymoorNinoRuinsVariant1States)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorNinoRuinsVariant2States, sizeof(g_klaymoorNinoRuinsVariant2States)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorNinoRuinsVariant3CollisionShape, sizeof(g_klaymoorNinoRuinsVariant3CollisionShape)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorNinoRuinsVariant3States, sizeof(g_klaymoorNinoRuinsVariant3States)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorNinoRuinsVariant4CollisionShape, sizeof(g_klaymoorNinoRuinsVariant4CollisionShape)},
    {"DAT/ST35T.BIN", (void *)&g_klaymoorPathTestShape, sizeof(g_klaymoorPathTestShape)},
    {"DAT/ST5301T.BIN", (void *)&g_klaymoorTrainScenesActions, sizeof(g_klaymoorTrainScenesActions)},
    {"DAT/ST5301T.BIN", (void *)&g_klaymoorTrainScenesCollisionShape, sizeof(g_klaymoorTrainScenesCollisionShape)},
    {"DAT/ST5301T.BIN", (void *)&g_klaymoorTrainScenesStates, sizeof(g_klaymoorTrainScenesStates)},
    {"DAT/ST5302T.BIN", (void *)&g_klaymoorTrainScenesActions, sizeof(g_klaymoorTrainScenesActions)},
    {"DAT/ST5302T.BIN", (void *)&g_klaymoorTrainScenesCollisionShape, sizeof(g_klaymoorTrainScenesCollisionShape)},
    {"DAT/ST5302T.BIN", (void *)&g_klaymoorTrainScenesStates, sizeof(g_klaymoorTrainScenesStates)},
    {"DAT/ST53T.BIN", (void *)&g_klaymoorTrainScenesActions, sizeof(g_klaymoorTrainScenesActions)},
    {"DAT/ST53T.BIN", (void *)&g_klaymoorTrainScenesCollisionShape, sizeof(g_klaymoorTrainScenesCollisionShape)},
    {"DAT/ST53T.BIN", (void *)&g_klaymoorTrainScenesStates, sizeof(g_klaymoorTrainScenesStates)},
    {0},
};
