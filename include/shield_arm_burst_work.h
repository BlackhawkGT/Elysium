#ifndef MML2_SHIELD_ARM_BURST_WORK_H
#define MML2_SHIELD_ARM_BURST_WORK_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct ShieldArmBurstWork {
    HitRecord hit;
    uint8_t unused[8];
    int16_t attack, spare;
    int16_t remainingSteps, totalSteps, targetSize, size;
    uint8_t tail[4];
} ShieldArmBurstWork;

#endif
