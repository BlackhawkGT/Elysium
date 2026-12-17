#ifndef MML2_TEXTURE_ANIMATION_CALLBACKS_H
#define MML2_TEXTURE_ANIMATION_CALLBACKS_H

#include "entity.h"
#include "texture_value_animation.h"

void AdvanceOrRemoveSmallEntity(SmallEntity *self);
void StepAllAnimatedValueSequences(SmallEntity *unused);
void StepAnimatedValueSequence(TextureValueAnimation *animation);

/* Six VRAM moves that scroll stage 0's animated textures. */
typedef struct Stage00TextureMove {
    uint8_t page;
    uint8_t size;
    uint8_t period;
    uint8_t scrollShift;
    uint8_t destinationX;
    uint8_t destinationY;
    uint8_t sourceX;
    uint8_t sourceY;
} Stage00TextureMove;

extern Stage00TextureMove g_stage00TextureMoves[6];

#endif
