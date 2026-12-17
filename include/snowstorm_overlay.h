#ifndef MML2_SNOWSTORM_OVERLAY_H
#define MML2_SNOWSTORM_OVERLAY_H

#include "scalar_types.h"

typedef struct SnowstormOverlayWave {
    uint16_t baseShade;
    uint16_t shadeAmplitude;
    short xSpeed;
    short zSpeed;
} SnowstormOverlayWave;

extern SnowstormOverlayWave g_snowstormOverlayWaves[2];

#endif
