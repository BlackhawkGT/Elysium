#ifndef MML2_JANFODEN_COMBAT_H
#define MML2_JANFODEN_COMBAT_H

#include "entity.h"
#include "flag_names.h"
#include "state_tables.h"

extern ActorFunc g_janfodenSteps[5];
extern uint8_t g_janfodenAttackSteps[40];

uint32_t Janfoden_TakeHit(Actor *self);
void Janfoden_WaitForPlayer(Actor *self);
void Janfoden_AimAtPlayer(Actor *self);
void Janfoden_FireAtPlayer(Actor *self);
void Janfoden_WalkTowardPlayer(Actor *self);
void Janfoden_ChargeAtPlayer(Actor *self);

#endif
