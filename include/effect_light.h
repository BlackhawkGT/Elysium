#ifndef MML2_EFFECT_LIGHT_H
#define MML2_EFFECT_LIGHT_H

#include "scalar_types.h"

typedef struct EffectLight {
    uint32_t arcShape;
    uint32_t color;
    int16_t x;
    int16_t y;
    uint32_t outerColor;
    int16_t z;
    uint16_t _12;
    uint16_t innerSize;
    uint16_t size;
} EffectLight;

#endif
