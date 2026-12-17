#ifndef MML2_GLYDE_DRACHE_STATE1_H
#define MML2_GLYDE_DRACHE_STATE1_H

#include "entity_pool_updates.h"

extern ModelFunc g_glydeDracheAceFightSteps[];

int GlydeDracheAce_TakeDamage(Model *self);
void GlydeDracheAce_RetreatSmoking(Model *self);
void GlydeDrache_Destroy(Model *self);

#endif
