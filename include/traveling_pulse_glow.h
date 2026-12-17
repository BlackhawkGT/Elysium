#ifndef MML2_TRAVELING_PULSE_GLOW_H
#define MML2_TRAVELING_PULSE_GLOW_H

#include "scalar_types.h"

typedef struct TravelingPulseGlowData {
    uint16_t distance;
    uint8_t pulsePhase;
    uint8_t _03[13];
} TravelingPulseGlowData;

#define TRAVELING_PULSE_GLOW_DATA(e) ((TravelingPulseGlowData *)&(e)->data)

#endif
