#ifndef MML2_TOWNSPERSON_CALLBACKS_H
#define MML2_TOWNSPERSON_CALLBACKS_H

#include "entity.h"
#include "townsperson_data.h"
#include "state_tables.h"

extern ActorFunc g_townspersonStates[4];
extern TownspersonMotion g_pokteTownspersonMotions[74];
extern CollisionShape g_townspersonCollisionShape;
extern CollisionCylinder g_townspersonSmallExtraShape;
extern CollisionCylinder g_townspersonLargeExtraShape;

void AnimateTownsperson(Actor *self);
void Townsperson_ChooseInitialState(Actor *self);

#endif
