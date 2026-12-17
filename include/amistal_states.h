#ifndef MML2_AMISTAL_STATES_H
#define MML2_AMISTAL_STATES_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_amistalStates[4];
extern ActorFunc g_amistalSteps[2];

uint32_t Amistal_TakeDamage(Actor *self);

#endif
