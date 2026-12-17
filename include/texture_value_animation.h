#ifndef MML2_TEXTURE_VALUE_ANIMATION_H
#define MML2_TEXTURE_VALUE_ANIMATION_H

#include "scalar_types.h"

typedef struct TextureAnimationFrame {
    uint16_t a, b;
} TextureAnimationFrame;

typedef struct TextureValueAnimation {
    uint8_t flags, count, index, timer;
    uint32_t *out;
    union {
        uint32_t *colorOutput;
        uint32_t pad8;
    } output;
    uint16_t *seq;
    TextureAnimationFrame *tbl;
} TextureValueAnimation;

#endif
