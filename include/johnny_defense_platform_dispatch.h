#ifndef MML2_JOHNNY_DEFENSE_PLATFORM_DISPATCH_H
#define MML2_JOHNNY_DEFENSE_PLATFORM_DISPATCH_H
#include "entity.h"
#include "johnny_defense_platform_functions.h"
#include "state_tables.h"
uint32_t Johnny_DefensePlatform_UpdateCollisionFlags(Actor *self);
extern ActorFunc g_johnnyDefensePlatformSteps[12];
#endif
