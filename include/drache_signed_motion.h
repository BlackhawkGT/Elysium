#ifndef MML2_DRACHE_SIGNED_MOTION_H
#define MML2_DRACHE_SIGNED_MOTION_H

#include "entity.h"

typedef union DracheSignedMotionData {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, pitchSpeed)];
        int16_t pitchSpeed;
        int16_t turnSpeed;
        int16_t pitchAcceleration;
        int16_t turnAcceleration;
    } turning;
} DracheSignedMotionData;

#define DRACHE_SIGNED_MOTION(model) (((DracheSignedMotionData *)(model))->turning)

#endif
