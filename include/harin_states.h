#ifndef MML2_HARIN_STATES_H
#define MML2_HARIN_STATES_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_harinStates[4];
extern ActorFunc g_harinSteps[10];
extern int16_t g_harinHeadings[];

uint32_t Harin_MoveWithCollision(Actor *self);
uint32_t Harin_TakeHit(Actor *self);
int Harin_TurnTowardPlayer(Actor *self, int bias, int turnSpeed);

#endif
