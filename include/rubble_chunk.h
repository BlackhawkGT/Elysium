#ifndef MML2_RUBBLE_CHUNK_H
#define MML2_RUBBLE_CHUNK_H

#include "collision_shape.h"
#include "scalar_types.h"

extern CollisionShape g_rubbleChunkCollisionShapes[4];
extern CollisionCylinder g_rubbleChunkExtraCollisionShapes[1];
extern uint8_t g_rubbleChunkSizesByStage[48][4];

#endif
