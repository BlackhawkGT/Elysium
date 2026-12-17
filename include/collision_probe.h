#ifndef MML2_COLLISION_PROBE_H
#define MML2_COLLISION_PROBE_H

#include "scalar_types.h"

typedef struct CollisionProbe {
    struct EntityBody *entity;
    int16_t kind;
    int16_t argument;
    uint32_t contactDamage;
} CollisionProbe;

#endif
