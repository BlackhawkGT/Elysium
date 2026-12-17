#ifndef MML2_GLYDE_DRACHE_PLATFORM_INIT_H
#define MML2_GLYDE_DRACHE_PLATFORM_INIT_H

#include "collision_shape.h"

extern CollisionShape g_glydeDracheDefensePlatformCollisionShape;
extern CollisionShape g_glydeDracheDefensePlatformVariant1CollisionShape[2];

struct Model;
void GlydeDrache_DefensePlatform_Variant1_Init(struct Model *self);

#endif
