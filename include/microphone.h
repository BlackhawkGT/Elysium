#ifndef MML2_MICROPHONE_H
#define MML2_MICROPHONE_H

#include "collision_shape.h"
#include "entity.h"

extern CollisionShape g_microphoneStage02CollisionShape;
extern CollisionShape g_microphoneStage03CollisionShape[];

void UpdateMicrophone_Stage02(Model *self);
void UpdateMicrophone_Stage03(Model *self);

#endif
