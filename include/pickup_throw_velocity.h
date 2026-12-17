#ifndef MML2_PICKUP_THROW_VELOCITY_H
#define MML2_PICKUP_THROW_VELOCITY_H

#include "entity.h"

typedef struct PickupThrowVelocity {
    ShortVector velocity;
    int16_t heading;
} PickupThrowVelocity;

extern int16_t g_pickupThrowTurns[8];

#endif
