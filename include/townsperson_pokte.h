#ifndef MML2_TOWNSPERSON_POKTE_H
#define MML2_TOWNSPERSON_POKTE_H

#include "callbacks_entity.h"
#include "collision_shape.h"
#include "entity.h"

extern ActorFunc g_townspersonPokteStates[4];
extern CollisionShape g_townspersonPokteCollisionShape;
extern CollisionCylinder g_townspersonPokteExtraCollisionShapes[1];
extern CollisionCylinder g_townspersonPokteLargeExtraCollisionShapes[1];

void UpdateTownsperson_Pokte(Actor *self);
void Townsperson_Pokte_Init(Actor *self);

#endif
