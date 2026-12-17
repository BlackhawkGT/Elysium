#ifndef MML2_QUAILBON_PATH_H
#define MML2_QUAILBON_PATH_H

#include "scalar_types.h"

struct Actor;

extern int16_t g_quailbonPathDepth;

int Quailbon_FindPathDirection(void *self, int x, int y);
int Quailbon_SearchGridPath(int cellX, int cellZ, int depth, int cameFrom);

int IsGridCellBlocked(int cellX, int cellZ);

void Quailbon_MoveAndUpdateCell(struct Actor *self, unsigned int unusedA, unsigned int unusedB, int speed);

#endif
