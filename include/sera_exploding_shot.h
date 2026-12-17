#ifndef MML2_SERA_EXPLODING_SHOT_H
#define MML2_SERA_EXPLODING_SHOT_H

#include "scene_objects.h"

typedef int (*SeraExplodingShotStateFunc)(SceneObject *self, ExplodingShotData *data);

extern SeraExplodingShotStateFunc g_seraExplodingShotStates[3];

int SeraExplodingShot_Init(SceneObject *self, ExplodingShotData *data);
int SeraExplodingShot_ChargeWhileAiming(SceneObject *self, ExplodingShotData *data);
int SeraExplodingShot_FlyAtTarget(SceneObject *self, ExplodingShotData *data);
void SeraExplodingShot_SpawnGroundShockwaveAndRemove(SceneObject *self, ExplodingShotData *data);
void UpdateSeraExplodingShot(SceneObject *self);

#endif
