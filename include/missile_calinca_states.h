#ifndef MML2_MISSILE_CALINCA_STATES_H
#define MML2_MISSILE_CALINCA_STATES_H

#include "entity.h"
#include "hit_record.h"
#include "scalar_types.h"

typedef uint32_t (*CalincaMissileStateFunc)(SceneObject *self, HitRecord *hit);

extern CalincaMissileStateFunc g_gemeinschaftGlydeCarShotStates[2];

#endif
