#ifndef MML2_SERA_CIRCLING_ORB_H
#define MML2_SERA_CIRCLING_ORB_H

#include "scene_objects.h"

typedef int (*SeraCirclingOrbStateFunc)(SceneObject *self, SeraCirclingOrbData *data);

extern SeraCirclingOrbStateFunc g_seraCirclingOrbStates[4];

int SeraCirclingOrb_Init(SceneObject *self, SeraCirclingOrbData *data);
int SeraCirclingOrb_OrbitAndBrighten(SceneObject *self, SeraCirclingOrbData *data);
int SeraCirclingOrb_FlyAtPlayer(SceneObject *self, SeraCirclingOrbData *data);
int SeraCirclingOrb_FadeOut(SceneObject *self, SeraCirclingOrbData *data);
void SeraCirclingOrb_SpawnExplosionAndRemove(SceneObject *self);
void UpdateSeraCirclingOrb(SceneObject *self);
int SeraCirclingOrb_ApplyDamage(SceneObject *self, SeraCirclingOrbData *data);

#endif
