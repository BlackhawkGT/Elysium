#ifndef MML2_GAS_CLOUD_STATES_H
#define MML2_GAS_CLOUD_STATES_H

#include "entity.h"
#include "scalar_types.h"
#include "scene_objects.h"

typedef int (*GasCloudStateFunc)(SceneObject *, GasCloudData *);
extern GasCloudStateFunc g_gasCloudStates[2];

#endif
