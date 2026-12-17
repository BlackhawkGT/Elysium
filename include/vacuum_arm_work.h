#ifndef MML2_VACUUM_ARM_WORK_H
#define MML2_VACUUM_ARM_WORK_H

#include "scalar_types.h"

typedef struct ParticleSet {
    uint8_t angle[16];
    uint8_t radius[16];
    uint8_t timeLeft[16];
    uint8_t size[16];
} ParticleSet;

#endif
