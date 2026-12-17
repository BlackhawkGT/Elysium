#include "actor_state_dispatch.h"
#include "state_tables.h"
#include "puurian_callbacks.h"

void Puurian_Init(Actor *self);
void Puurian_RunStep(Actor *self);
void Puurian_Die(Actor *self);
void Puurian_PlayIdleAnimation(Actor *self);
void Puurian_WaitForPlayer(Actor *self);
void Puurian_StartSpitting(Actor *self);
void Puurian_SpitPods(Actor *self);
void Puurian_PauseBetweenAttacks(Actor *self);
void Puurian_StartNextAttack(Actor *self);
void Puurian_RecoverFromStagger(Actor *self);
void Puurian_GuardAfterHit(Actor *self);
void Puurian_ExplodeBeforeDeath(Actor *self);

/* 0x80105114 in DAT/ST13T.BIN */
ActorFunc g_puurianStates[] = {
    Puurian_Init,
    Puurian_RunStep,
    Puurian_Die,
};

/* 0x80105120 in DAT/ST13T.BIN */
ActorFunc g_puurianSteps[] = {
    Puurian_PlayIdleAnimation,  Puurian_WaitForPlayer,       Puurian_StartSpitting,
    Puurian_SpitPods,           Puurian_PauseBetweenAttacks, Puurian_StartNextAttack,
    Puurian_RecoverFromStagger, Puurian_GuardAfterHit,       Puurian_ExplodeBeforeDeath,
};
