#ifndef MML2_OBJECT_REMOVED_AT_FLOOR_H
#define MML2_OBJECT_REMOVED_AT_FLOOR_H

#include "entity.h"
#include "scalar_types.h"

typedef uint32_t (*SpinningMissileStateFunc)(SceneObject *, struct SpinningMissileData *);
extern SpinningMissileStateFunc g_spinningMissileStates[2];

uint32_t SpinningMissile_AimFromModelPart(SceneObject *missile, struct SpinningMissileData *missileData);
uint32_t SpinningMissile_FlySpinning(SceneObject *missile, struct SpinningMissileData *missileData);

#endif
