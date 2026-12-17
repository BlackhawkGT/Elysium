#ifndef MML2_FINGERII_CALBANIA_CONTROLLER_H
#define MML2_FINGERII_CALBANIA_CONTROLLER_H

#include "state_tables.h"

extern ActorFunc g_fingeriiCalbaniaPlainsStates[];

void Fingerii_CalbaniaPlains_TakeDamage(Actor *self);
void Fingerii_CalbaniaPlains_UpdatePartEffects(Actor *self);

#endif
