#ifndef MML2_FRONGEL_MANDA_STEPS_H
#define MML2_FRONGEL_MANDA_STEPS_H

#include "callbacks_entity.h"
#include "entity.h"
#include "state_tables.h"

void Frongel_MandaRuins_HaltWithMotion0(Actor *self);
uint32_t Frongel_MandaRuins_TakeDamage(Actor *self);
uint32_t Frongel_MoveWithCollision(Actor *self);

extern ActorFunc g_frongelMandaRuinsSteps[11];

#endif
