#ifndef MML2_TOY_DUCK_FUNCTIONS_H
#define MML2_TOY_DUCK_FUNCTIONS_H

#include "scalar_types.h"

struct Model;

void StopToyDuck(struct Model *self);
int CheckToyDuckHit(struct Model *self);
uint32_t ToyDuck_MoveWithCollision(struct Model *self);
uint32_t ToyDuck_BounceOffCollision(struct Model *self);

#endif
