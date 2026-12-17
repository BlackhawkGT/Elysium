#ifndef MML2_EXTENDING_BEAM_STYLES_H
#define MML2_EXTENDING_BEAM_STYLES_H

#include "scalar_types.h"

typedef struct ExtendingBeamStyle {
    uint32_t headColors[2];
    uint32_t segmentColors[2];
    uint16_t initialLength;
    uint16_t reservedLength;
    uint16_t extensionSpeed;
    uint16_t lifetime;
    uint8_t size;
    signed char harmless;
    uint8_t hitRadius;
    uint8_t reservedRadius;
} ExtendingBeamStyle;

#endif
