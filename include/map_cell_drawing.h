#ifndef MML2_MAP_CELL_DRAWING_H
#define MML2_MAP_CELL_DRAWING_H

#include "camera.h"
#include "entity.h"
#include "angles.h"
#include "game_globals.h"
#include "map_render_state.h"

#define nearMinX (*(int16_t *)FAST_MEMORY(0x1F800188))
#define nearMaxX (*(int16_t *)FAST_MEMORY(0x1F80018A))
#define nearMaxZ (*(int16_t *)FAST_MEMORY(0x1F80018C))
#define nearMinZ (*(int16_t *)FAST_MEMORY(0x1F80018E))
#define viewEdgeSlope1 (*(int16_t *)FAST_MEMORY(0x1F800190))
#define viewEdgeSlope2 (*(int16_t *)FAST_MEMORY(0x1F800192))

void SetMapPieceDetailLevel(int cellX, int cellZ, short detail, short *spot);
void DrawVisibleMapCells(void);
void DrawVisibleMapCellsFogged(void);
void SetMapPieceDetailLevels(void);
void DrawVisibleMapCellsFoggedColorAdjusted(void);
void DrawMapCellRowsColorAdjusted(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ);
void DrawMapCellColumnsColorAdjusted(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ);
void DrawMapCellTilesColorAdjusted(int cellX, int cellZ, int cell, int16_t *spot);
void DrawMapCellsFacingX(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ);
void DrawMapCellsFacingZ(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ);
void DrawMapCellRows(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ);
void DrawMapCellColumns(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ);
void TestMapPrimitiveVisibility(int cellX, int cellZ, int cell, int16_t *spot);
void DrawMapCellTiles(int cellX, int cellZ, int cell, int16_t *spot);

static inline int GetMapVisibilityHeight(int pitch, uint8_t *heightScale)
{
    return (rcossin_tbl[(-pitch & ANGLE_MASK) * 2] * (*heightScale + 1)) >> 4;
}

#endif
