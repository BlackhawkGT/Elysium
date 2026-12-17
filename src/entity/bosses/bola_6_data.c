#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"

#include "callback_adapters.h"
#include "entity.h"
#include "collision_shape.h"
#include "face_animation.h"
void Bola_MandaRuinsB_FadeWithRings(Actor *self);
void BolaShared_MandaRuinsB_FadeOutOnCue3(Actor *self);
void Bola_FadeInOnCue4(Actor *self);
void Bola_StopBobbingOnCue5(Actor *self);
void Bola_StartBobbing(Actor *self);
void Bola_MandaRuinsB_SceneCueAnimation18Then19(Actor *self);
void BolaShared_MandaRuinsB_FadeOutOnCue2(Actor *self);
void Bola_Variant0_RunLeaderStep(Actor *self);
void Bola_Variant0_RunFollowerStep(Actor *self);

/* 0x80105000 */
ActorFunc g_bolaMandaRuinsBVariant1Variants[] = {
    Bola_MandaRuinsB_FadeWithRings,
    BolaShared_MandaRuinsB_FadeOutOnCue3,
    Bola_FadeInOnCue4,
    Bola_StopBobbingOnCue5,
};

/* 0x80105040 */
ActorFunc g_bolaMandaRuinsBVariant2SceneSteps[] = {
    Bola_StartBobbing,
    Bola_MandaRuinsB_SceneCueAnimation18Then19,
    BolaShared_MandaRuinsB_FadeOutOnCue2,
    DoNothing,
};

/* 0x80107BFC in DAT/ST12T.BIN */
ActorFunc g_bolaVariant0Variants[] = {
    Bola_Variant0_RunLeaderStep,
    Bola_Variant0_RunFollowerStep,
    Bola_Variant0_RunFollowerStep,
};

FaceStep g_reporterStage02PartSwap0[1] = {
    /* 0 */ FACE_SHOW_STOP(0, 1),
};

FaceStep g_reporterStage02PartSwap1[1] = {
    /* 0 */ FACE_SHOW_STOP(1, 1),
};

FaceStep g_reporterStage02PartSwap2[6] = {
    /* 0 */ FACE_SHOW(1, 3),
    /* 1 */ FACE_SHOW(0, 2),
    /* 2 */ FACE_SHOW(1, 2),
    /* 3 */ FACE_SHOW(0, 3),
    /* 4 */ FACE_SHOW(1, 3),
    /* 5 */ FACE_SHOW_LOOP(0, 3),
};

/* 0x800F1280 */
FaceAnimation g_reporterStage02PartSwaps[3] = {
    g_reporterStage02PartSwap0,
    g_reporterStage02PartSwap1,
    g_reporterStage02PartSwap2,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_bola_6_data[] = {
    {"DAT/ST02T.BIN", (void *)&g_reporterStage02PartSwap0, sizeof(g_reporterStage02PartSwap0)},
    {"DAT/ST02T.BIN", (void *)&g_reporterStage02PartSwap1, sizeof(g_reporterStage02PartSwap1)},
    {"DAT/ST02T.BIN", (void *)&g_reporterStage02PartSwap2, sizeof(g_reporterStage02PartSwap2)},
    {"DAT/ST02T.BIN", (void *)&g_reporterStage02PartSwaps, sizeof(g_reporterStage02PartSwaps)},
    {"DAT/ST12T.BIN", (void *)&g_bolaVariant0Variants, sizeof(g_bolaVariant0Variants)},
    {"DAT/ST13T.BIN", (void *)&g_bolaMandaRuinsBVariant1Variants, sizeof(g_bolaMandaRuinsBVariant1Variants)},
    {"DAT/ST13T.BIN", (void *)&g_bolaMandaRuinsBVariant2SceneSteps, sizeof(g_bolaMandaRuinsBVariant2SceneSteps)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVariant0Variants, sizeof(g_bolaVariant0Variants)},
    {0},
};
