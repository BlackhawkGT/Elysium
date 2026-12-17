#ifndef MML2_RUNTIME_EFFECT_TABLES_H
#define MML2_RUNTIME_EFFECT_TABLES_H

#include "scalar_types.h"

typedef struct AnimatedSpriteVariant {
    uint16_t texturePage;
    uint16_t clut;
    uint16_t semitransparency;
    int16_t sound;
} AnimatedSpriteVariant;

#endif
