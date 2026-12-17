#include "map_cell_drawing.h"
#include "sine_cosine_table.h"

/* The packed cell table uses local row and column offsets. */
/* 0x8002D168 */
void DrawMapCellColumnsColorAdjusted(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
{
    int inNearRange;
    int cameraCell;
    int16_t spot[4];
    int row;
    int col;
    int col0;
    int col1;
    int distance;
    int startSlope;
    int endSlope;
    if (((g_cameraState.rotation.angles.yaw - ANGLE_45) & 0x800) != 0) {
        startSlope = viewEdgeSlope1;
        endSlope = viewEdgeSlope2;
        distance = (g_cameraPosition.z + 256) / 512 - minZ + 62;
    } else {
        startSlope = viewEdgeSlope2;
        endSlope = viewEdgeSlope1;
        distance = (g_cameraPosition.z + 256) / 512 - minZ + 65;
    }
    cameraCell = (g_cameraPosition.x + 256) / 512;
    spot[1] = ((((SinCosPair *)rcossin_tbl)[-g_cameraState.rotation.angles.pitch & ANGLE_MASK].s *
                (g_mapVisibilityHeightScale + 1)) >>
               4) +
              g_cameraPosition.y;
    spot[3] = 400;
    for (col = minZ; (uint32_t)col <= maxZ; col++, distance--) {
        col0 = ViewEdgeBound(distance, startSlope, cameraCell + 61); /* widescreen */
        col1 = ViewEdgeBound(distance, endSlope, cameraCell + 66); /* widescreen */
        if (col0 < minX || col0 > maxX) {
            col0 = minX;
        }
        if (col1 < minX || col1 > maxX) {
            col1 = maxX;
        }
        if (col >= nearMinZ && col <= nearMaxZ) {
            inNearRange = 1;
        } else {
            inNearRange = 0;
        }
        spot[2] = (col << 9) - 0x7f00;
        for (row = col0; row <= col1; row++) {
            if (!inNearRange || row < nearMinX || row > nearMaxX) {
                spot[0] = (row << 9) - 0x7f00;
                g_currentMapCell = &g_mapCells[g_mapCellCountX * (col - g_mapCellMinZ) + (row - g_mapCellMinX)];
                if (*(int16_t *)g_currentMapCell < 0) {
                    DrawMapCellTilesColorAdjusted(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}
