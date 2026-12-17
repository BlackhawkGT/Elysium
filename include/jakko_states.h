#ifndef MML2_JAKKO_STATES_H
#define MML2_JAKKO_STATES_H

#include "state_tables.h"

extern ActorFunc g_jakkoStates[];
extern ActorFunc g_jakkoAttackVariants[];

uint32_t Jakko_ApplyDamage(Actor *self);

#endif
