#ifndef MML2_KONI_STATES_H
#define MML2_KONI_STATES_H

#include "entity.h"
#include "state_tables.h"

extern ActorFunc g_koniStates[3];
extern int16_t g_koniHopMoveByFrame[16];
extern uint16_t g_koniFleeAngles[8];
extern CollisionShape g_koniCollisionShape;
extern CollisionCylinder g_koniExtraCollisionShapes[1];

#endif
