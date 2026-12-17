#ifndef MML2_BLITZKRIEG_MISSILE_STEPS_H
#define MML2_BLITZKRIEG_MISSILE_STEPS_H

#include "state_tables.h"

extern SceneObjectFunc g_blitzkriegMissileSteps[1];
void BlitzkriegMissile_AddHitSphere(SceneObject *self);

void BlitzkriegMissile_FlyAtPlayer(SceneObject *self);

#endif
