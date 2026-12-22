#ifndef MML2_HOROKKO_AIRBORNE_H
#define MML2_HOROKKO_AIRBORNE_H

#include "entity.h"

void Horokko_FlyAfterThrow(Actor *self);
uint32_t Horokko_FlyUntilWallHit(Actor *self, uint32_t heading);

#endif
