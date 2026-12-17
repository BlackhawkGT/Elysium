#ifndef MML2_BAL_KACCHE_DEFENSE_AREA_H
#define MML2_BAL_KACCHE_DEFENSE_AREA_H

#include "scalar_types.h"

#define BAL_KACCHE_HIT_WALL 0x1

extern CollisionShape g_balKacchePatrollerCollisionShape;
extern CollisionCylinder g_balKacchePatrollerExtraCollisionShapes[1];
extern uint8_t g_balKacchePatrollerStatsPairs[4];
extern uint8_t g_balKacchePatrollerVariants[4];

#endif
