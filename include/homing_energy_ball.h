#ifndef MML2_HOMING_ENERGY_BALL_H
#define MML2_HOMING_ENERGY_BALL_H

#include "scalar_types.h"

struct SceneObject;

void HomingEnergyBall_SpawnExplosion(struct SceneObject *self);
void HomingEnergyBall_SpawnBurst(struct SceneObject *self, uint8_t kind);

#endif
