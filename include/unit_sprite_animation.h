#ifndef MML2_UNIT_SPRITE_ANIMATION_H
#define MML2_UNIT_SPRITE_ANIMATION_H

#include "scalar_types.h"

typedef struct UnitSpriteAnimationData {
    int16_t timer;
    signed char frame;
    signed char step;
    uint8_t _04[12];
} UnitSpriteAnimationData;

/* The same animation, drawn turned by a random angle. */
typedef struct AngledSpriteAnimationData {
    int16_t timer;
    int16_t angle;
    signed char frame;
    signed char step;
    uint8_t _06[10];
} AngledSpriteAnimationData;

#endif
