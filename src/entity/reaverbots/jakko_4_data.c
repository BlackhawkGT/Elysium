#include "jakko_stage00.h"
#include "state_tables.h"
#include "game_globals.h"
#include "golbesh_steps.h"
#include "jakko_manda_ruins_states.h"
#include "jakko_states.h"
#include "reaverbot_functions.h"
#include "jakko_carried.h"
#include "scalar_types.h"

void Jakko_RunDefeatSequence(Actor *self);
void Jakko_RunCarriedSteps(Actor *self);
void Stage00Miniature_Init(Actor *self);
void Stage00Miniature_AimAtPlayer(Actor *self);
void Stage00Miniature_PlayAnimation(Actor *self);
void Stage00Miniature_PlayRandomAnimations(Actor *self);
void Stage00Miniature_ReactToHits(Actor *self);
void Stage00Miniature_CycleFaceTexture(Actor *self);
void Stage00Miniature_PickAnimationWithPad(Actor *self);

/* 0x800EF6E0 */
ActorFunc g_jakkoStage00States[] = {
    Stage00Miniature_Init,
    Stage00Miniature_AimAtPlayer,
    Stage00Miniature_PlayAnimation,
    Stage00Miniature_PlayRandomAnimations,
    Stage00Miniature_ReactToHits,
    Stage00Miniature_CycleFaceTexture,
    Stage00Miniature_PickAnimationWithPad,
};

void Jakko_Init(Actor *self);
void Jakko_Appear(Actor *self);
void Jakko_Attack(Actor *self);
void Jakko_SinkIntoGround(Actor *self);
void Jakko_RunSwoopInStep(Actor *self);
void Jakko_RunRiseStep(Actor *self);
void Jakko_RunCircleStep(Actor *self);
void Jakko_DropToFloor(Actor *self);
void Jakko_MandaRuins_HoverInCircles(Actor *self);
void Jakko_MandaRuins_TurnTowardPlayer(Actor *self);
void Jakko_MandaRuins_DiveAtPlayer(Actor *self);
void Jakko_MandaRuins_ReturnHome(Actor *self);
void Jakko_MandaRuins_DashNearPlayer(Actor *self);

/* 0x800FD33C in DAT/ST0E01T.BIN */
ActorFunc g_jakkoStates[] = {
    Jakko_Init, Jakko_Appear, Jakko_Attack, Jakko_RunCarriedSteps, Jakko_RunDefeatSequence, Jakko_SinkIntoGround,
};

/* 0x800FD358 in DAT/ST0E01T.BIN */
ActorFunc g_jakkoAppearVariants[] = {
    Jakko_RunSwoopInStep,
    Jakko_RunRiseStep,
};

/* 0x800FD374 in DAT/ST0E01T.BIN */
ActorFunc g_jakkoAttackVariants[] = {
    Jakko_RunCircleStep,
    Jakko_DropToFloor,
};

/* 0x80107668 in DAT/ST12T.BIN */
ActorFunc g_jakkoMandaRuinsAttackSteps[] = {
    Jakko_MandaRuins_HoverInCircles, Jakko_MandaRuins_TurnTowardPlayer, Jakko_MandaRuins_DiveAtPlayer,
    Jakko_MandaRuins_ReturnHome,     Jakko_MandaRuins_DashNearPlayer,
};

void Jakko_Carried(Actor *self);
void Jakko_MoveUntilAnimationEnds(Actor *self);
void Jakko_MandaRuins_RiseToHeight(Actor *self);
void Jakko_MandaRuins_Carried(Actor *self);

/* 0x800FD39C in DAT/ST0E01T.BIN */
ActorFunc g_jakkoCarriedSteps[] = {
    Jakko_Carried,
    Jakko_FlyAfterThrow,
    Jakko_MoveUntilAnimationEnds,
};

/* 0x80107664 in DAT/ST12T.BIN */
ActorFunc g_jakkoMandaRuinsRiseSteps[] = {
    Jakko_MandaRuins_RiseToHeight,
};

/* 0x8010768C in DAT/ST12T.BIN */
ActorFunc g_jakkoMandaRuinsCarriedSteps[] = {
    Jakko_MandaRuins_Carried,
    Jakko_FallAfterThrow,
};

/* 0x800FD330 in DAT/ST0E01T.BIN */
CollisionCylinder g_jakkoExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, 384 },
};

/* 0x800FD354 in DAT/ST0E01T.BIN */
uint8_t g_jakkoModels[4] = {
    1,
    0,
    0,
    0,
};

/* 0x80107644 in DAT/ST12T.BIN */
int16_t g_jakkoAttackRanges[4] = {
    1024,
    512,
    256,
    0,
};

/* 0x8010767C in DAT/ST12T.BIN */
signed char g_jakkoHoverWaits[16] = {
    60, 120, 60, 90, 60, 120, 60, 90, 60, 120, 60, 90, 60, 120, 60, 90,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_jakko_4_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_jakkoStage00States, sizeof(g_jakkoStage00States)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoAppearVariants, sizeof(g_jakkoAppearVariants)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoAttackVariants, sizeof(g_jakkoAttackVariants)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoCarriedSteps, sizeof(g_jakkoCarriedSteps)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoExtraCollisionShapes, sizeof(g_jakkoExtraCollisionShapes)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoModels, sizeof(g_jakkoModels)},
    {"DAT/ST0E01T.BIN", (void *)&g_jakkoStates, sizeof(g_jakkoStates)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoAppearVariants, sizeof(g_jakkoAppearVariants)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoAttackVariants, sizeof(g_jakkoAttackVariants)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoCarriedSteps, sizeof(g_jakkoCarriedSteps)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoExtraCollisionShapes, sizeof(g_jakkoExtraCollisionShapes)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoModels, sizeof(g_jakkoModels)},
    {"DAT/ST0E02T.BIN", (void *)&g_jakkoStates, sizeof(g_jakkoStates)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoAppearVariants, sizeof(g_jakkoAppearVariants)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoAttackVariants, sizeof(g_jakkoAttackVariants)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoCarriedSteps, sizeof(g_jakkoCarriedSteps)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoExtraCollisionShapes, sizeof(g_jakkoExtraCollisionShapes)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoModels, sizeof(g_jakkoModels)},
    {"DAT/ST0ET.BIN", (void *)&g_jakkoStates, sizeof(g_jakkoStates)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoAppearVariants, sizeof(g_jakkoAppearVariants)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoAttackVariants, sizeof(g_jakkoAttackVariants)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoCarriedSteps, sizeof(g_jakkoCarriedSteps)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoExtraCollisionShapes, sizeof(g_jakkoExtraCollisionShapes)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoModels, sizeof(g_jakkoModels)},
    {"DAT/ST1001T.BIN", (void *)&g_jakkoStates, sizeof(g_jakkoStates)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoAppearVariants, sizeof(g_jakkoAppearVariants)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoAttackVariants, sizeof(g_jakkoAttackVariants)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoCarriedSteps, sizeof(g_jakkoCarriedSteps)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoExtraCollisionShapes, sizeof(g_jakkoExtraCollisionShapes)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoModels, sizeof(g_jakkoModels)},
    {"DAT/ST10T.BIN", (void *)&g_jakkoStates, sizeof(g_jakkoStates)},
    {"DAT/ST12T.BIN", (void *)&g_jakkoAttackRanges, sizeof(g_jakkoAttackRanges)},
    {"DAT/ST12T.BIN", (void *)&g_jakkoHoverWaits, sizeof(g_jakkoHoverWaits)},
    {"DAT/ST12T.BIN", (void *)&g_jakkoMandaRuinsAttackSteps, sizeof(g_jakkoMandaRuinsAttackSteps)},
    {"DAT/ST12T.BIN", (void *)&g_jakkoMandaRuinsCarriedSteps, sizeof(g_jakkoMandaRuinsCarriedSteps)},
    {"DAT/ST12T.BIN", (void *)&g_jakkoMandaRuinsRiseSteps, sizeof(g_jakkoMandaRuinsRiseSteps)},
    {"DAT/ST14T.BIN", (void *)&g_jakkoAttackRanges, sizeof(g_jakkoAttackRanges)},
    {"DAT/ST14T.BIN", (void *)&g_jakkoHoverWaits, sizeof(g_jakkoHoverWaits)},
    {"DAT/ST14T.BIN", (void *)&g_jakkoMandaRuinsAttackSteps, sizeof(g_jakkoMandaRuinsAttackSteps)},
    {"DAT/ST14T.BIN", (void *)&g_jakkoMandaRuinsCarriedSteps, sizeof(g_jakkoMandaRuinsCarriedSteps)},
    {"DAT/ST14T.BIN", (void *)&g_jakkoMandaRuinsRiseSteps, sizeof(g_jakkoMandaRuinsRiseSteps)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoAppearVariants, sizeof(g_jakkoAppearVariants)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoAttackVariants, sizeof(g_jakkoAttackVariants)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoCarriedSteps, sizeof(g_jakkoCarriedSteps)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoExtraCollisionShapes, sizeof(g_jakkoExtraCollisionShapes)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoModels, sizeof(g_jakkoModels)},
    {"DAT/ST22T.BIN", (void *)&g_jakkoStates, sizeof(g_jakkoStates)},
    {0},
};
