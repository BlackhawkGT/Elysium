#include "game_globals.h"
#include "state_tables.h"
#include "scalar_types.h"

void Mirumijee_Idle(Actor *self);
void Mirumijee_WalkForward(Actor *self);
void Mirumijee_WalkInCurve(Actor *self);
void Mirumijee_LookAround(Actor *self);
void Mirumijee_TurnAwayFromWall(Actor *self);
void Mirumijee_FallOffEdge(Actor *self);
void Mirumijee_ChasePlayer(Actor *self);
void Mirumijee_PounceAtPlayer(Actor *self);
void Mirumijee_BounceOffWall(Actor *self);
void Mirumijee_SlideBackFromHit(Actor *self);
void Mirumijee_KnockedIntoAir(Actor *self);

/* 0x800FB688 in DAT/ST36T.BIN */
ActorFunc g_mirumijeeSteps[] = {
    Mirumijee_Idle,
    Mirumijee_WalkForward,
    Mirumijee_WalkInCurve,
    Mirumijee_WalkInCurve,
    Mirumijee_LookAround,
    Mirumijee_TurnAwayFromWall,
    Mirumijee_FallOffEdge,
    Mirumijee_ChasePlayer,
    Mirumijee_PounceAtPlayer,
    Mirumijee_BounceOffWall,
    Mirumijee_SlideBackFromHit,
    Mirumijee_KnockedIntoAir,
    Mirumijee_SlideBackFromHit,
};

void Mirumijee_Init(Actor *self);
void Mirumijee_WaitToActivate(Actor *self);
void Mirumijee_RunStep(Actor *self);
void Mirumijee_RunLiftedStep(Actor *self);
void Mirumijee_Explode(Actor *self);
void Mirumijee_Despawn(Actor *self);
void Mirumijee_Carried(Actor *self);
void Mirumijee_FallAfterThrow(Actor *self);

/* 0x80107CF4 in DAT/ST12T.BIN */
ActorFunc g_mirumijeeStates[] = {
    Mirumijee_Init,          Mirumijee_WaitToActivate, Mirumijee_RunStep,
    Mirumijee_RunLiftedStep, Mirumijee_Explode,        Mirumijee_Despawn,
};

/* 0x80107D50 in DAT/ST12T.BIN */
ActorFunc g_mirumijeeLiftedSteps[] = {
    Mirumijee_Carried,
    Mirumijee_FallAfterThrow,
};

/* 0x80107CE4 in DAT/ST12T.BIN */
signed char g_mirumijeeTurnSpeeds[16] = {
    64, 48, 96, 48, 96, 48, 64, 48, 64, 48, 96, 48, 96, 48, 64, 48,
};

/* 0x80107D40 in DAT/ST12T.BIN */
uint8_t g_mirumijeeRandomSteps[16] = {
    1, 1, 1, 2, 2, 2, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4,
};
