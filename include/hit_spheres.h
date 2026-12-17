#ifndef MML2_HIT_SPHERES_H
#define MML2_HIT_SPHERES_H

#include "hit_sphere.h"

/* Class bits of a hit sphere id. Class 7 has no row in the collision table. */
#define HIT_CLASS_MASK 0xe00000
#define HIT_CLASS_MUTED 0xe00000

extern HitSphere g_hitSpheres[96];

extern uint32_t g_hitSphereCount;

#endif
