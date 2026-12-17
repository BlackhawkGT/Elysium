#ifndef MML2_MAMMOO_CHARGER_STATES_H
#define MML2_MAMMOO_CHARGER_STATES_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_mammooVariant1Steps[2];
extern ActorFunc g_mammooVariant4Steps[8];

uint32_t Mammoo_ApplyDamage(Actor *self);
void SetMammooHitSphere(Actor *self, int defeated);

#endif
