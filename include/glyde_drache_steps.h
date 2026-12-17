#ifndef MML2_GLYDE_DRACHE_STEPS_H
#define MML2_GLYDE_DRACHE_STEPS_H

#include "callbacks_entity.h"
#include "state_tables.h"

extern ModelFunc g_glydeDracheDefensePlatformVariant1Steps[2];

uint8_t *GlydeDrache_FireShot(struct Model *self, int side, int maxAim);

#endif
