#ifndef MML2_DATA_FLUTTER_FIRE_STEPS_H
#define MML2_DATA_FLUTTER_FIRE_STEPS_H

#include "scalar_types.h"

struct Actor;
uint32_t Data_FlutterFire_StickToFloor(struct Actor *self, uint32_t collisionGroups);

void Data_FlutterFire_RunStep(struct Actor *self);

#endif
