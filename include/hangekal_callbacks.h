#ifndef MML2_HANGEKAL_CALLBACKS_H
#define MML2_HANGEKAL_CALLBACKS_H

#include "entity.h"
#include "handler_tables.h"
#include "hangekal.h"
#include "state_tables.h"

typedef void (*HangekalFunc)(Actor *self, HangekalData *data);

extern Handler g_hangekalStates[5];
extern HangekalFunc g_hangekalSteps[];
extern HangekalFunc g_hangekalCarriedSteps[2];
extern ActorDataFunc g_hangekalVariant1States[3];
extern HangekalFunc g_hangekalVariant1Steps[5];
extern signed char g_hangekalVariant1WaitTimes[16];
void Hangekal_SetHitSphere(Actor *self, HangekalData *data);

#endif
