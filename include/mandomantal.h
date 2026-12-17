#ifndef MML2_MANDOMANTAL_H
#define MML2_MANDOMANTAL_H

#include "entity.h"

extern void (*g_mandomantalSteps[])(Actor *);

void Mandomantal_SpawnElectricBall(Actor *self);
void Mandomantal_RunStep(Actor *self);
uint32_t Mandomantal_MoveWithCollision(Actor *self);
uint32_t Mandomantal_TakeHit(Actor *self);

#endif
