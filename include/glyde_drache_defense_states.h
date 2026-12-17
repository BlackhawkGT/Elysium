#ifndef MML2_GLYDE_DRACHE_DEFENSE_STATES_H
#define MML2_GLYDE_DRACHE_DEFENSE_STATES_H

#include "glyde_drache_nino_states.h"

extern ModelFunc g_glydeDracheDefensePlatformStates[];
extern ModelFunc g_glydeDracheDefensePlatformSteps[6];
uint32_t GlydeDrache_DefensePlatform_TestMapCollision(struct Model *self);

#endif
