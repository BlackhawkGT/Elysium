#include "collision_cell_tests.h"

int CollideWithCellShape01(short *box, int shapeType);
int CollideWithCellShape2(short *box, int shapeType);
int CollideWithCellShape3(short *box, int shapeType);
int CollideWithCellShape4(int16_t *box, int mode);
int CollideWithCellShape5(short *box, int shapeType);

/* 0x800DB834 - collision test of each map cell shape; shapes 0 and 1 share one test */
CellBoxTest g_cellShapeCollisionTests[] = {
    CollideWithCellShape01, CollideWithCellShape01, CollideWithCellShape2,
    CollideWithCellShape3,  CollideWithCellShape4,  CollideWithCellShape5,
};
