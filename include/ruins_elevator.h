#ifndef MML2_RUINS_ELEVATOR_H
#define MML2_RUINS_ELEVATOR_H

#include "collision_shape.h"

#define FLAG_RUINS_ELEVATOR_RIDE_CHOSEN 0x702

extern CollisionShape g_ruinsElevatorCollisionShape;
extern CollisionCylinder g_ruinsElevatorShapesTurned0[1];
extern CollisionCylinder g_ruinsElevatorShapesTurned90[1];
extern CollisionCylinder g_ruinsElevatorShapesTurned180[1];
extern CollisionCylinder g_ruinsElevatorShapesTurned270[1];

#endif
