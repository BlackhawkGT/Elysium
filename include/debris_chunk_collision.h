#ifndef MML2_DEBRIS_CHUNK_COLLISION_H
#define MML2_DEBRIS_CHUNK_COLLISION_H

#include "collision_shape.h"
#include "scalar_types.h"

extern CollisionShape g_debrisChunkCollisionBounds;

#define g_debrisChunkCollisionShape (*(uint32_t *)(void *)&g_debrisChunkCollisionBounds.minX)
#define g_debrisChunkCollisionShapeY (*(uint32_t *)(void *)&g_debrisChunkCollisionBounds.minY)
#define g_debrisChunkCollisionShapeZ (*(uint32_t *)(void *)&g_debrisChunkCollisionBounds.minZ)

#endif
