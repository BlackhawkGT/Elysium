#ifndef MML2_MAP_SWEEP_RUNTIME_H
#define MML2_MAP_SWEEP_RUNTIME_H

#include "collision_shape.h"
#include "collision_cell_tests.h"
#include "map_height.h"
#include "map_cell_list.h"
#include "map_collision_work.h"
#include "scalar_types.h"

typedef struct SweepCollisionOffset {
    short x, y, z;
} SweepCollisionOffset;

int CollideBoxWithCellShape(CollisionShape *box, uint16_t type, int shapeHit);

#endif
