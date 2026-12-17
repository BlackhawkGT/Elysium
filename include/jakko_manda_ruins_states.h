#ifndef MML2_JAKKO_MANDA_RUINS_STATES_H
#define MML2_JAKKO_MANDA_RUINS_STATES_H

#include "state_tables.h"

extern ActorFunc g_jakkoMandaRuinsAttackSteps[];
uint32_t Jakko_TakeDamage(Actor *self);
void Jakko_FallAfterThrow(Actor *self);
void TurnToFacePoint(Actor *self, EntityPosition *point, int turnSpeed);

#endif
