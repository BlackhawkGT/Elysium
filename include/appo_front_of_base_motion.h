#ifndef MML2_APPO_FRONT_OF_BASE_MOTION_H
#define MML2_APPO_FRONT_OF_BASE_MOTION_H

#include "scalar_types.h"

struct Actor;
uint32_t AppoAndDah_FrontOfBase_FallAndBounce(struct Actor *self, uint32_t heading);
void AppoAndDah_FrontOfBase_TumbleAfterThrow(Actor *self);
void AppoAndDah_FrontOfBase_LandAfterThrow(Actor *self);
void AppoAndDah_FrontOfBase_WaitAtRouteEnd(Actor *self);

#endif
