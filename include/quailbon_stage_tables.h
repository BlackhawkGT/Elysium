#ifndef MML2_QUAILBON_STAGE_TABLES_H
#define MML2_QUAILBON_STAGE_TABLES_H

#include "scalar_types.h"

extern uint8_t g_quailbonGridStart[52];
extern uint8_t g_quailbonTargetVariants[4];
/* x, z for each of the 4 targets. */
extern int16_t g_quailbonTargetSpots[8];
extern uint8_t g_quailbonVariants[4];
/* x, z, heading for each of the 3 Quailbons. */
extern int16_t g_quailbonSpots[9];
/* Map cell x, map cell z, grid index for each of the 8 cells that block a grid square. */
extern uint8_t g_quailbonGridBlockCells[24];
extern Actor *g_quailbons[3];
extern uint8_t g_glydesBaseFirstHintShown, g_glydesBaseSecondHintShown;
extern uint32_t g_glydesBaseAreaTimer;

#endif
