#ifndef MML2_COLLISION_SHAPE_H
#define MML2_COLLISION_SHAPE_H

#include "scalar_types.h"

typedef struct CollisionCylinder {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t radius;
    int16_t minY;
    int16_t maxY;
} CollisionCylinder;

typedef struct CollisionShape {
    int16_t minX;
    int16_t maxX;
    int16_t minY;
    int16_t maxY;
    int16_t minZ;
    int16_t maxZ;
} CollisionShape;

#endif
