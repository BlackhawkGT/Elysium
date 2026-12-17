#ifndef MML2_BLITZKRIEG_LINKED_MISSILE_H
#define MML2_BLITZKRIEG_LINKED_MISSILE_H

#include "entity.h"

extern void (*g_blitzkriegMissileLinkedSteps[2])(SceneObject *self);
void BlitzkriegMissile_SyncLinkedModel(SceneObject *self);
void BlitzkriegMissile_AddLinkedHitSphere(SceneObject *self);

void BlitzkriegMissile_AimFromParentPart(SceneObject *self);
void BlitzkriegMissile_HomeInOnPlayer(SceneObject *self);

#endif
