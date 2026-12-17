#ifndef MML2_EXTENDING_BEAM_WORK_H
#define MML2_EXTENDING_BEAM_WORK_H

#include "entity.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct ExtendingBeamWork {
    HitRecord hit;
    ShortVector endpoint;
    int16_t unused;
    int32_t remainingLength;
    int32_t soundHandle;
    int16_t timeLeft;
    signed char size;
    uint8_t reservedTail[5];
} ExtendingBeamWork;

#endif
