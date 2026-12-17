#ifndef MML2_QUAILBON_TARGET_CELLS_H
#define MML2_QUAILBON_TARGET_CELLS_H

#include "scalar_types.h"

typedef struct QuailbonTargetCell {
    uint8_t x, z;
} QuailbonTargetCell;

extern QuailbonTargetCell g_quailbonTargetCells[16];
extern uint8_t g_quailbonGrid[56];
#define g_quailbonGridRow1Column3 (g_quailbonGrid[10])

#endif
