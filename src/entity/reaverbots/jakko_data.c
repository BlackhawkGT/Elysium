#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_steps.h"
#include "jakko_carried.h"
#include "jakko_manda_ruins_states.h"
#include "jakko_stage00.h"
#include "jakko_states.h"
#include "jakko_step_tables.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

void Jakko_MandaRuins_Init(Actor *self);
void Jakko_MandaRuins_Rise(Actor *self);
void Jakko_MandaRuins_Attack(Actor *self);
void Jakko_MandaRuins_RunCarriedSteps(Actor *self);

/* 0x8010764C in DAT/ST12T.BIN */
ActorFunc g_jakkoMandaRuinsStates[] = {
    Jakko_MandaRuins_Init, Jakko_MandaRuins_Rise, Jakko_MandaRuins_Attack, Jakko_MandaRuins_RunCarriedSteps, Jakko_Die,
};

/* 0x800FD38C in DAT/ST0E01T.BIN */
uint16_t g_jakkoCircleTimes[8] = {
    300, 150, 180, 150, 150, 180, 150, 300,
};

/* 0x80107638 in DAT/ST12T.BIN */
CollisionCylinder g_jakkoMandaRuinsExtraCollisionShapes[1] = {
    { 0, 0, 0, 128, -256, 256 },
};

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
ActorFunc g_stage00MiniatureStates[] = {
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
int16_t g_jakkoAttackRanges[7] = {
    1024,
    512,
    256,
    0,
    /* The PS1 reads these after the table (DAT/ST14T.BIN), so Jakkos that drop in only attack once they're hit */
    -25952,
    -32754,
    -25548,
};

/* 0x8010767C in DAT/ST12T.BIN */
signed char g_jakkoHoverWaits[16] = {
    60, 120, 60, 90, 60, 120, 60, 90, 60, 120, 60, 90, 60, 120, 60, 90,
};

void Jakko_StartSwoopIn(Actor *self);
void Jakko_SwoopIn(Actor *self);
void Jakko_PauseThenAttack(Actor *self);
void Jakko_StartRiseFromGround(Actor *self);
void Jakko_CirclePlayer(Actor *self);
void Jakko_FlankTarget(Actor *self);
void Jakko_SpinInPlace(Actor *self);
void Jakko_ShootAtPlayer(Actor *self);

/* 0x800FD360 in DAT/ST0E01T.BIN */
ActorFunc g_jakkoSwoopInSteps[] = {
    Jakko_StartSwoopIn,
    Jakko_SwoopIn,
    Jakko_PauseThenAttack,
};

/* 0x800FD36C in DAT/ST0E01T.BIN */
ActorFunc g_jakkoRiseSteps[] = {
    Jakko_StartRiseFromGround,
    Jakko_RiseFromGround,
};

/* 0x800FD37C in DAT/ST0E01T.BIN */
ActorFunc g_jakkoCircleSteps[] = {
    Jakko_CirclePlayer,
    Jakko_FlankTarget,
    Jakko_SpinInPlace,
    Jakko_ShootAtPlayer,
};
