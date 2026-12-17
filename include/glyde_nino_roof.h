#ifndef MML2_GLYDE_NINO_ROOF_H
#define MML2_GLYDE_NINO_ROOF_H

#include "state_tables.h"

typedef union GlydeAnimationFrame {
    uint32_t word;
    struct {
        uint8_t animation;
        uint8_t previousAnimation;
        uint8_t poseSet;
        signed char frame;
    } fields;
} GlydeAnimationFrame;

#define GLYDE_ANIMATION_FRAME_MASK 0xFF0000FFU
#define GLYDE_ANIMATION_FRAME(animation, frame) ((uint32_t)(animation) | ((uint32_t)(uint8_t)(frame) << 24))

extern ActorFunc g_glydeNinoRoofStates[2];
extern ActorFunc g_glydeNinoRoofVariants[3];

void Glyde_NinoRoof_Init(Actor *self);
void Glyde_NinoRoof_RunVariant(Actor *self);

#endif
