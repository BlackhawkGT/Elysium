#ifndef MML2_MIDOSU_STATE_STEPS_H
#define MML2_MIDOSU_STATE_STEPS_H

#include "state_tables.h"

extern ActorFunc g_midosuSwimSteps[6];
extern ActorFunc g_midosuLastSurvivorSteps[4];
extern ActorFunc g_midosuFloorSteps[3];

uint32_t Midosu_ApplyDamage(Actor *self);
void Midosu_DieAndDropPickups(Actor *self);
uint32_t Midosu_MoveWithCollisionAndBody(Actor *self);

#endif
