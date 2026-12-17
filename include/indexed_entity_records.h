#ifndef MML2_INDEXED_ENTITY_RECORDS_H
#define MML2_INDEXED_ENTITY_RECORDS_H

#include "collision_shape.h"
#include "scalar_types.h"

typedef struct WorldMapCursorData {
    CollisionShape collisionShapes[1];
    uint16_t tiltByDirection[32];
} WorldMapCursorData;

#endif
