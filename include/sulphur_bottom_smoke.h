#ifndef MML2_SULPHUR_BOTTOM_SMOKE_H
#define MML2_SULPHUR_BOTTOM_SMOKE_H

#include "scalar_types.h"

typedef struct SulphurBottomSmokeData {
    union {
        int32_t value;
        struct {
            uint16_t low;
            uint16_t high;
        } halves;
    } frame;
    uint8_t unused[28];
} SulphurBottomSmokeData;

#endif
