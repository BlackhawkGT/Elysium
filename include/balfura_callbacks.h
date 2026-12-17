#ifndef MML2_BALFURA_CALLBACKS_H
#define MML2_BALFURA_CALLBACKS_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_balfuraStates[4];
extern ActorFunc g_balfuraFlightSteps[2];
void AddBalfuraHitSphere(Actor *self);

void Balfura_RunFlightSteps(Actor *self);
void Balfura_Die(Actor *self);

#endif
