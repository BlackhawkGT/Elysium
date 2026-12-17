#ifndef MML2_FRONGEL_MANDA_VARIANT_STEPS_H
#define MML2_FRONGEL_MANDA_VARIANT_STEPS_H

#include "entity.h"
#include "state_tables.h"

void Frongel_Variant1_HaltWithMotion0(Actor *self);
void Frongel_Carried(Actor *self);
void Frongel_FallAfterThrow(Actor *self);

extern ActorFunc g_frongelVariant1Steps[12];
extern ActorFunc g_frongelVariant1CarriedSteps[2];

#endif
