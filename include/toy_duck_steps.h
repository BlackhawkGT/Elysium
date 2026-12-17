#ifndef MML2_TOY_DUCK_STEPS_H
#define MML2_TOY_DUCK_STEPS_H

#include "effect_functions.h"

extern ModelFunc g_toyDuckSteps[6];

void ToyDuck_Stop(struct Model *self);
void ToyDuck_Rest(struct Model *self);
void ToyDuck_GlideWhenHitWhileRidden(struct Model *self);
void ToyDuck_FallAndBounce(struct Model *self);
void ToyDuck_HopWhenBumped(struct Model *self);

#endif
