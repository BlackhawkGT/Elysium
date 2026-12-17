#ifndef MML2_FINGERII_ABANDONED_MINE_CONTROLLER_H
#define MML2_FINGERII_ABANDONED_MINE_CONTROLLER_H

#include "entity_variant_dispatch.h"
#include "fingerii.h"
#include "state_tables.h"

extern FingeriiVariantFunc g_fingeriiStates[];
void Fingerii_TakeDamage(Actor *self, FingeriiRisingData *work);
void Fingerii_UpdatePartEffects(Actor *self, FingeriiRisingData *work);

#endif
