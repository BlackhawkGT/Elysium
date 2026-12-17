#ifndef MML2_ANIMATED_SPRITES_H
#define MML2_ANIMATED_SPRITES_H

#include "scalar_types.h"

typedef struct AnimatedSpritesWork {
    int16_t timeLeft, activeCount;
    signed char framesLeft[4];
    struct {
        uint32_t xy, z;
    } points[4];
} AnimatedSpritesWork;

void DrawAnimatedSprites(void *self, AnimatedSpritesWork *work);

#define ANIMATED_SPRITE_PALETTE_BITS 0x7c1000

#endif
