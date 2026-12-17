#ifndef MML2_SERA_HOMING_SHOT_UPDATE_H
#define MML2_SERA_HOMING_SHOT_UPDATE_H

#include "scene_objects.h"

typedef int (*SeraHomingShotStateFunc)(SceneObject *self, HomingShotData *data);

extern SeraHomingShotStateFunc g_seraHomingShotStates[2];

void SeraHomingShot_SpawnExplosionAndRemove(SceneObject *self);
void UpdateSeraHomingShot(SceneObject *self);

#endif
