#ifndef MML2_PIG_UPDATE_H
#define MML2_PIG_UPDATE_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_pigStates[];
extern ActorFunc g_pigRoamSteps[];
void Pig_SetHitSpheres(Actor *self);
int Pig_TakeDamage(Actor *self);

#endif
