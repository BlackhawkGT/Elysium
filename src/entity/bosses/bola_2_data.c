#include "bola_train_scenes.h"
#include "boss_master_tables2.h"
#include "character_functions.h"
#include "entity_variant_dispatch.h"
#include "game_functions.h"
#include "state_tables.h"
#include "tron_story.h"
#include "bola_calls.h"
#include "bola_kon.h"
#include "entity_helpers.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Bola_TrainScenes_Init(Actor *self, BolaSceneData *data, EventScene *scene);
void Bola_Pokte_Init(Actor *self);
void Bola_Pokte_RunSceneStep(Actor *self);
void Birdbot_GlydesBaseA_TalkAtCueTime65(Actor *self);
void Birdbot_GlydesBaseA_Variant3(Actor *self);
void Birdbot_GlydesBaseA_Variant4(Actor *self);

/* 0x800EE8FC in DAT/ST5301T.BIN */
BolaSceneAction g_bolaTrainScenesStates[] = {
    Bola_TrainScenes_Init,
    Bola_TrainScenes_RunAction,
};

/* 0x800F45CC */
ActorFunc g_bolaPokteStates[] = {
    Bola_Pokte_Init,
    Bola_Pokte_RunSceneStep,
};

/* 0x8010237C in DAT/ST3001T.BIN */
ActorFunc g_birdbotGlydesBaseAVariants[] = {
    DoNothing,
    Birdbot_GlydesBaseA_BlinkTwiceAndAnimateOnSignal,
    Birdbot_GlydesBaseA_TalkAtCueTime65,
    Birdbot_GlydesBaseA_Variant3,
    Birdbot_GlydesBaseA_Variant4,
    Birdbot_GlydesBaseA_Variant4,
    Birdbot_GlydesBaseA_Variant4,
};

void Bola_Variant0_FollowerVanish(Actor *self);
void Bola_Variant0_FollowerReappearAndChooseAttack(Actor *self);
void Bola_Variant0_FollowerFireVolleys(Actor *self);
void Bola_Variant0_LeapAtPlayer(Actor *self);
void Bola_Variant0_FollowerBurstFloorAndVanish(Actor *self);

/* 0x80107C38 in DAT/ST12T.BIN */
ActorFunc g_bolaFollowerSteps[] = {
    Bola_Variant0_FollowerVanish, Bola_Variant0_FollowerReappearAndChooseAttack, Bola_Variant0_FollowerFireVolleys,
    Bola_Variant0_LeapAtPlayer,   Bola_Variant0_FollowerBurstFloorAndVanish,     DoNothing,
};

void Bola_InitVariantAnimation4(struct Actor *self);
void Bola_MandaRuinsB_Variant1_RunVariant(Actor *self);

/* 0x80104FF8 in DAT/ST13T.BIN */
ActorFunc g_bolaMandaRuinsBVariant1States[] = {
    Bola_InitVariantAnimation4,
    Bola_MandaRuinsB_Variant1_RunVariant,
};

void Bola_TrainScenes_FadeInOnCues(Actor *self, BolaSceneData *data, EventScene *scene);
void Bola_ApplySceneCues(Actor *self, BolaSceneData *data, EventScene *scene);
void Bola_TrainScenes_FadeOutOnCues(Actor *self, BolaSceneData *data, EventScene *scene);
void Bola_InitMotionList(Actor *self);
void BolaShared_MandaRuinsC_RiseAndFadeOut(Actor *self);
void BolaShared_MandaRuinsA_FadeInWithRings(Actor *self);
void Bola_SkipToSceneCue3Step(Actor *self);
void Bola_PlayAnimation20OnCue3(Actor *self);
void Bola_MandaRuinsA_SceneCueAnimation18Then21(Actor *self);
void Bola_SceneCueAnimation23To27(Actor *self);
void BolaShared_MandaRuinsA_FadeOutOnCue2(Actor *self);

/* 0x800EE904 in DAT/ST5301T.BIN */
BolaSceneAction g_bolaTrainScenesActions[] = {
    0, 0, Bola_TrainScenes_FadeInOnCues, Bola_ApplySceneCues, Bola_TrainScenes_FadeOutOnCues, 0, 0, 0, 0,
};

/* 0x801068D8 */
ActorFunc g_bolaMandaRuinsCVariant1States[] = {
    Bola_InitMotionList,
    BolaShared_MandaRuinsC_RiseAndFadeOut,
    RemoveActorState,
};

/* 0x80107C98 */
ActorFunc g_bolaMandaRuinsAAppearSteps[] = {
    BolaShared_MandaRuinsA_FadeInWithRings,
    Bola_SkipToSceneCue3Step,
    Bola_PlayAnimation20OnCue3,
};

/* 0x80107CA4 */
ActorFunc g_bolaMandaRuinsADefeatedSceneSteps[] = {
    Bola_MandaRuinsA_SceneCueAnimation18Then21,
    Bola_SceneCueAnimation23To27,
    BolaShared_MandaRuinsA_FadeOutOnCue2,
};

void Bola_ApplyDemoSceneCues(Actor *self, EventScene *scene);
void Bola_InitHidden(Actor *self);
void BolaShared_FadeInWithRaisedRings(Actor *self, BolaSceneData *fade);
void BolaShared_NinoRuins_FadeOutWithRings(Actor *self, short *data);

/* 0x800F5D58 */
ActorSceneFunc g_reporterStage03Variants[] = {
    Bola_ApplyDemoSceneCues,
};

/* 0x800FA084 in DAT/ST3501T.BIN */
Handler g_bolaNinoRuinsAVariant1States[] = {
    Bola_InitHidden,
    BolaShared_FadeInWithRaisedRings,
    BolaShared_NinoRuins_FadeOutWithRings,
};

/* 0x80105038 */
ActorFunc g_bolaMandaRuinsBVariant2States[] = {
    Bola_InitVariantAnimation7,
    Bola_MandaRuinsB_Variant2_RunSceneStep,
};

void Bola_InitVariantAnimation28(struct Actor *self);
void Bola_MandaRuinsA_Variant1_RunVariant(struct Actor *self);

/* 0x80107C88 in DAT/ST12T.BIN */
ActorFunc g_bolaMandaRuinsAVariant1States[] = {
    Bola_InitVariantAnimation28,
    Bola_MandaRuinsA_Variant1_RunVariant,
};

/* 0x800EE8E0 */
CollisionShape g_bolaTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800EE8EC */
signed char g_bolaTrainScenesFadeDelays[16] = {
    18, 16, 18, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0, 0, 0,
};

/* 0x800F45B4 */
CollisionShape g_bolaPokteCollisionShape[2] = {
    { -32, 32, -32, 0, -32, 32 },
    { -128, 128, -32, 0, -128, 128 },
};

/* 0x800F45E4 */
signed char g_bolaFadeDelays[16] = {
    18, 16, 18, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0, 0, 0,
};

/* 0x800FA074 */
signed char g_bolaNinoRuinsFadeDelays[16] = {
    18, 16, 18, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0, 0, 0,
};

/* 0x80104FE0 */
CollisionShape g_bolaVariantAnimation4CollisionShape = { -32, 32, -32, 0, -32, 32 };

/* 0x80104FEC */
CollisionShape g_bolaVariantAnimation4GoalCollisionShape = { -128, 128, -32, 0, -128, 128 };

/* 0x80105020 */
CollisionShape g_bolaVariantAnimation7CollisionShape = { -32, 32, -32, 0, -32, 32 };

/* 0x8010502C */
CollisionShape g_bolaVariantAnimation7GoalCollisionShape = { -128, 128, -32, 0, -128, 128 };

/* 0x801068F0 */
signed char g_bolaMandaRuinsCFadeDelays[16] = {
    18, 16, 18, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0, 0, 0,
};

/* 0x80107B90 in DAT/ST12T.BIN */
CollisionShape g_bolaBossCollisionShape = { -32, 32, -32, 0, -32, 32 };

/* 0x80107C28 in DAT/ST12T.BIN */
uint8_t g_bolaVolleyCounts[16] = {
    3, 3, 3, 6, 3, 6, 3, 3, 3, 3, 6, 3, 3, 3, 3, 6,
};

/* 0x80107C50 in DAT/ST12T.BIN */
PaddedShortVector g_bolaVolleyPoints[3] = {
    { 0, -16, -32, 0 },
    { 48, 32, 80, 0 },
    { -48, 32, 96, 0 },
};

/* 0x80107CC0 */
CollisionShape g_bolaMandaRuinsAVariant2CollisionShape = {
    -32, 32, -192, 0, -32, 32,
};

/* 0x80105010 in DAT/ST13T.BIN */
signed char g_bolaMandaRuinsBVariant1FadeDelays[16] = {
    18, 16, 18, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0, 0, 0,
};

/* 0x80105050 in DAT/ST13T.BIN */
signed char g_bolaMandaRuinsBVariant2FadeDelays[16] = {
    18, 16, 18, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0, 0, 0,
};

/* 0x80107CB0 in DAT/ST12T.BIN */
signed char g_bolaMandaRuinsAFadeDelays[16] = {
    18, 16, 18, 20, 18, 20, 20, 22, 24, 26, 22, 24, 26, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_bola_2_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_reporterStage03Variants, sizeof(g_reporterStage03Variants)},
    {"DAT/ST12T.BIN", (void *)&g_bolaBossCollisionShape, sizeof(g_bolaBossCollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_bolaFadeDelays, sizeof(g_bolaFadeDelays)},
    {"DAT/ST12T.BIN", (void *)&g_bolaFollowerSteps, sizeof(g_bolaFollowerSteps)},
    {"DAT/ST12T.BIN", (void *)&g_bolaMandaRuinsAAppearSteps, sizeof(g_bolaMandaRuinsAAppearSteps)},
    {"DAT/ST12T.BIN", (void *)&g_bolaMandaRuinsADefeatedSceneSteps, sizeof(g_bolaMandaRuinsADefeatedSceneSteps)},
    {"DAT/ST12T.BIN", (void *)&g_bolaMandaRuinsAFadeDelays, sizeof(g_bolaMandaRuinsAFadeDelays)},
    {"DAT/ST12T.BIN", (void *)&g_bolaMandaRuinsAVariant1States, sizeof(g_bolaMandaRuinsAVariant1States)},
    {"DAT/ST12T.BIN", (void *)&g_bolaMandaRuinsAVariant2CollisionShape, sizeof(g_bolaMandaRuinsAVariant2CollisionShape)},
    {"DAT/ST12T.BIN", (void *)&g_bolaVolleyCounts, sizeof(g_bolaVolleyCounts)},
    {"DAT/ST12T.BIN", (void *)&g_bolaVolleyPoints, sizeof(g_bolaVolleyPoints)},
    {"DAT/ST13T.BIN", (void *)&g_bolaBossCollisionShape, sizeof(g_bolaBossCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_bolaFadeDelays, sizeof(g_bolaFadeDelays)},
    {"DAT/ST13T.BIN", (void *)&g_bolaFollowerSteps, sizeof(g_bolaFollowerSteps)},
    {"DAT/ST13T.BIN", (void *)&g_bolaMandaRuinsBVariant1FadeDelays, sizeof(g_bolaMandaRuinsBVariant1FadeDelays)},
    {"DAT/ST13T.BIN", (void *)&g_bolaMandaRuinsBVariant1States, sizeof(g_bolaMandaRuinsBVariant1States)},
    {"DAT/ST13T.BIN", (void *)&g_bolaMandaRuinsBVariant2FadeDelays, sizeof(g_bolaMandaRuinsBVariant2FadeDelays)},
    {"DAT/ST13T.BIN", (void *)&g_bolaMandaRuinsBVariant2States, sizeof(g_bolaMandaRuinsBVariant2States)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVariantAnimation4CollisionShape, sizeof(g_bolaVariantAnimation4CollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVariantAnimation4GoalCollisionShape, sizeof(g_bolaVariantAnimation4GoalCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVariantAnimation7CollisionShape, sizeof(g_bolaVariantAnimation7CollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVariantAnimation7GoalCollisionShape, sizeof(g_bolaVariantAnimation7GoalCollisionShape)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVolleyCounts, sizeof(g_bolaVolleyCounts)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVolleyPoints, sizeof(g_bolaVolleyPoints)},
    {"DAT/ST14T.BIN", (void *)&g_bolaMandaRuinsCFadeDelays, sizeof(g_bolaMandaRuinsCFadeDelays)},
    {"DAT/ST14T.BIN", (void *)&g_bolaMandaRuinsCVariant1States, sizeof(g_bolaMandaRuinsCVariant1States)},
    {"DAT/ST24T.BIN", (void *)&g_bolaFadeDelays, sizeof(g_bolaFadeDelays)},
    {"DAT/ST24T.BIN", (void *)&g_bolaPokteCollisionShape, sizeof(g_bolaPokteCollisionShape)},
    {"DAT/ST24T.BIN", (void *)&g_bolaPokteStates, sizeof(g_bolaPokteStates)},
    {"DAT/ST3001T.BIN", (void *)&g_birdbotGlydesBaseAVariants, sizeof(g_birdbotGlydesBaseAVariants)},
    {"DAT/ST30T.BIN", (void *)&g_birdbotGlydesBaseAVariants, sizeof(g_birdbotGlydesBaseAVariants)},
    {"DAT/ST3501T.BIN", (void *)&g_bolaNinoRuinsAVariant1States, sizeof(g_bolaNinoRuinsAVariant1States)},
    {"DAT/ST3501T.BIN", (void *)&g_bolaNinoRuinsFadeDelays, sizeof(g_bolaNinoRuinsFadeDelays)},
    {"DAT/ST35T.BIN", (void *)&g_bolaNinoRuinsAVariant1States, sizeof(g_bolaNinoRuinsAVariant1States)},
    {"DAT/ST35T.BIN", (void *)&g_bolaNinoRuinsFadeDelays, sizeof(g_bolaNinoRuinsFadeDelays)},
    {"DAT/ST5301T.BIN", (void *)&g_bolaTrainScenesActions, sizeof(g_bolaTrainScenesActions)},
    {"DAT/ST5301T.BIN", (void *)&g_bolaTrainScenesCollisionShape, sizeof(g_bolaTrainScenesCollisionShape)},
    {"DAT/ST5301T.BIN", (void *)&g_bolaTrainScenesFadeDelays, sizeof(g_bolaTrainScenesFadeDelays)},
    {"DAT/ST5301T.BIN", (void *)&g_bolaTrainScenesStates, sizeof(g_bolaTrainScenesStates)},
    {"DAT/ST5302T.BIN", (void *)&g_bolaTrainScenesActions, sizeof(g_bolaTrainScenesActions)},
    {"DAT/ST5302T.BIN", (void *)&g_bolaTrainScenesCollisionShape, sizeof(g_bolaTrainScenesCollisionShape)},
    {"DAT/ST5302T.BIN", (void *)&g_bolaTrainScenesFadeDelays, sizeof(g_bolaTrainScenesFadeDelays)},
    {"DAT/ST5302T.BIN", (void *)&g_bolaTrainScenesStates, sizeof(g_bolaTrainScenesStates)},
    {"DAT/ST53T.BIN", (void *)&g_bolaTrainScenesActions, sizeof(g_bolaTrainScenesActions)},
    {"DAT/ST53T.BIN", (void *)&g_bolaTrainScenesCollisionShape, sizeof(g_bolaTrainScenesCollisionShape)},
    {"DAT/ST53T.BIN", (void *)&g_bolaTrainScenesFadeDelays, sizeof(g_bolaTrainScenesFadeDelays)},
    {"DAT/ST53T.BIN", (void *)&g_bolaTrainScenesStates, sizeof(g_bolaTrainScenesStates)},
    {0},
};
