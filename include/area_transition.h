#ifndef MML2_AREA_TRANSITION_H
#define MML2_AREA_TRANSITION_H

#include "scalar_types.h"

typedef struct AreaTransition {
    signed char state;
    uint8_t placement;
    uint8_t doorId;
    signed char doorParam;
    uint8_t stage;
    uint8_t area;
    uint8_t eventSceneIndex;
    uint8_t doorStyle;
    int16_t doorX;
    int16_t doorY;
    int16_t doorZ;
    int16_t doorHeading;
    int16_t posX;
    int16_t posY;
    int16_t posZ;
    int16_t angle;
    uint8_t fadeOut;
    uint8_t fadeIn;
} AreaTransition;

extern AreaTransition g_areaTransition;

#endif
