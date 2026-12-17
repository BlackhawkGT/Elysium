#ifndef MML2_ENGURBOT_CALLBACKS_H
#define MML2_ENGURBOT_CALLBACKS_H

#include "collision_shape.h"
#include "scalar_types.h"
#include "state_tables.h"

extern CollisionShape g_engurbotCollisionShape[2];
extern ActorFunc g_engurbotStates[3];
extern ActorFunc g_darkEngurbotHoverSteps[];

#define ENGURBOT_HARMLESS 0x0001
#define ENGURBOT_FLIP 0x0004
#define ENGURBOT_DYING 0x0040

void DarkEngurbot_HoverAndDropHorokkos(Actor *self);
void DarkEngurbot_RecoverFromStagger(Actor *self);

#endif
