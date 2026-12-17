#ifndef MML2_ENTITY_ANIMATION_FUNCTIONS_H
#define MML2_ENTITY_ANIMATION_FUNCTIONS_H

#include "scalar_types.h"
#include "game_functions.h"

extern uint32_t g_usedModelPartGroups;

void FreeModelPartGroups(void *object);
void SetPrimaryMotionModeBits(struct Actor *object, unsigned a, unsigned b);
void SetSecondaryMotionModeBits(void *object, unsigned a, unsigned b);
void SetModelPartTransparency(struct Actor *object, int packedIndex, unsigned a, unsigned b);
void SetPrimaryAnimationFrameAndUpdate(void *object, int animation, int frame);
void StepPrimaryAnimation(void *object);

#endif
