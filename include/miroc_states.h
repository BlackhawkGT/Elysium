#ifndef MML2_MIROC_STATES_H
#define MML2_MIROC_STATES_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_mirocStates[6];
extern ActorFunc g_mirocSteps[8];

int Miroc_TakeDamage(Actor *self);
void Miroc_FallAndRecover(Actor *self);

#endif
