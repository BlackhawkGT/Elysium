#ifndef MML2_HOROKKO_STATE2_H
#define MML2_HOROKKO_STATE2_H

#include "entity.h"
#include "state_tables.h"

int Horokko_ApplyHitDamage(Actor *self);
uint32_t Golbesh_MoveWithCollision(Actor *self);
extern ActorFunc g_horokkoFightSteps[14];
void Horokko_StartMovingForward(Actor *self);

#endif
