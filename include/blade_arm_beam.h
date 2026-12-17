#ifndef MML2_BLADE_ARM_BEAM_H
#define MML2_BLADE_ARM_BEAM_H

#include "struct_copies.h"

typedef struct LaserTrail {
    uint16_t len;
    uint16_t f2;
    uint16_t f4;
    uint16_t idx;
    PaddedShortVector pts[8];
    uint16_t a[8];
    uint16_t b[8];
} LaserTrail;

#endif
