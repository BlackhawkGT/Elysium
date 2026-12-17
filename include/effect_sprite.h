#ifndef MML2_EFFECT_SPRITE_H
#define MML2_EFFECT_SPRITE_H

#include "scalar_types.h"

/* The effect queue keeps world position, depth, size and angle in a struct shaped like a POLY_FT4. */
typedef struct EffectSprite {
    uint32_t tag;
    uint32_t colorCode; /* 0x00BBGGRR color, code in the top byte */
    uint32_t xy;        /* world x (low half) and y (high half) */
    uint32_t uv0Clut;
    int32_t z;
    uint32_t uv1Tpage;
    uint32_t sizeAngle; /* size (low half) and rotation angle (high half) */
    uint32_t uv2;
    uint32_t x3y3;
    uint32_t uv3;
} EffectSprite;

typedef struct SpriteKeyframe {
    uint32_t color;
    uint8_t u0, v0;
    uint8_t u1, v1;
    uint8_t frames;
    uint8_t next;
    signed char sizeStep;
    uint8_t angleStep;
} SpriteKeyframe;

/* An animated sprite unit's frame list and the frame it shows. */
typedef struct AnimatedSpriteUnitData {
    SpriteKeyframe *frames;
    SpriteKeyframe *frame;
} AnimatedSpriteUnitData;

#define ANIMATED_SPRITE_UNIT_DATA(e) ((AnimatedSpriteUnitData *)&(e)->data)

typedef struct SpriteKeyframeSettings {
    uint16_t texturePage;
    uint16_t clut;
    uint16_t semitransparency;
    uint16_t unused;
} SpriteKeyframeSettings;

typedef struct {
    short vx, vy, vz, pad;
} FlameDrawPoint;

#endif
