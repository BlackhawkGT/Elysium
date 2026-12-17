#ifndef MML2_COLLISION_CELL_TESTS_H
#define MML2_COLLISION_CELL_TESTS_H

#include "collision_shape.h"
#include "map_piece.h"

typedef int (*CellBoxTest)(CollisionShape *box, int kind);

extern CellBoxTest g_cellShapeCollisionTests[];

int *GetMapPieceWorldPosition(uint16_t flags, int *count, short *position);
MapCell *GetMapCellAtPoint(short *point);
void TestCollisionShapeType(CollisionShape *box, uint16_t type, int mode);

#endif
