#ifndef MML2_AREA_SIGNAL_H
#define MML2_AREA_SIGNAL_H

#include "scalar_types.h"

typedef struct AreaSignal {
    uint32_t key;
    uint16_t lastFrame;
    uint16_t thisFrame;
} AreaSignal;

#define SIGNAL_EITHER_FRAME 0
#define SIGNAL_THIS_FRAME 1
#define SIGNAL_LAST_FRAME 2

#endif
