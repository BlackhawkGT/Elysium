#ifndef MML2_INMII_STEPS_H
#define MML2_INMII_STEPS_H

#include "callbacks_entity.h"
#include "entity.h"
#include "state_tables.h"

void Inmii_StartMovingWithMotion1(Actor *self);
uint32_t Inmii_TakeDamage(Actor *self);
uint32_t Inmii_TestCollision(Actor *self);
uint32_t Inmii_MoveAndBounceOffFloor(Actor *self, uint32_t heading);

extern ActorFunc g_inmiiStates[3];
extern ActorFunc g_inmiiWalkSteps[5];

#endif
