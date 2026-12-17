#ifndef MML2_ROLL_ENDING_H
#define MML2_ROLL_ENDING_H

#include "collision_shape.h"

struct Actor;

extern CollisionShape g_rollEndingCollisionShape;
void Roll_Ending_RunStep(struct Actor *self, void *context);

#endif
