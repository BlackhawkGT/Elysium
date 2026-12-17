#ifndef MML2_OBJECT_REMOVED_AT_FLOOR_H
#define MML2_OBJECT_REMOVED_AT_FLOOR_H

#include "entity.h"
#include "scalar_types.h"

typedef uint32_t (*FloorRemovedObjectStateFunc)(SceneObject *, struct SpinningMissileData *);
extern FloorRemovedObjectStateFunc g_objectRemovedAtFloorStates[2];

uint32_t MissileObject_AimFromModelPart(SceneObject *missile, struct SpinningMissileData *missileData);
uint32_t MissileObject_FlySpinning(SceneObject *missile, struct SpinningMissileData *missileData);

#endif
