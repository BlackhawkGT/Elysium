#include "map_cell_drawing.h"
#include "sine_cosine_table.h"

/* The packed cell table uses local row and column offsets. */
/* 0x8002CE50 */
void DrawMapCellRowsColorAdjusted(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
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
        distance = (g_cameraPosition.x + 256) / 512 - minX + 65;
    } else {
        startSlope = viewEdgeSlope2;
        endSlope = viewEdgeSlope1;
        distance = (g_cameraPosition.x + 256) / 512 - minX + 62;
    }
    cameraCell = (g_cameraPosition.z + 256) / 512;
    spot[1] = ((((SinCosPair *)rcossin_tbl)[-g_cameraState.rotation.angles.pitch & ANGLE_MASK].s *
                (g_mapVisibilityHeightScale + 1)) >>
               4) +
              g_cameraPosition.y;
    spot[3] = 400;
    for (row = minX; (uint32_t)row <= maxX; row++, distance--) {
        col0 = ViewEdgeBound(distance, startSlope, cameraCell + 61); /* widescreen */
        col1 = ViewEdgeBound(distance, endSlope, cameraCell + 66); /* widescreen */
        if (col0 < minZ || col0 > maxZ) {
            col0 = minZ;
        }
        if (col1 < minZ || col1 > maxZ) {
            col1 = maxZ;
        }
        if (row >= nearMinX && row <= nearMaxX) {
            inNearRange = 1;
        } else {
            inNearRange = 0;
        }
        spot[0] = (row << 9) - 0x7f00;
        for (col = col0; col <= col1; col++) {
            if (!inNearRange || col < nearMinZ || col > nearMaxZ) {
                spot[2] = (col << 9) - 0x7f00;
                g_currentMapCell = &g_mapCells[g_mapCellCountX * (col - g_mapCellMinZ) + (row - g_mapCellMinX)];
                if (*(int16_t *)g_currentMapCell < 0) {
                    DrawMapCellTilesColorAdjusted(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}
