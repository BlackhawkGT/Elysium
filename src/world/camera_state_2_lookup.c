#include "game_globals.h"
#include "map_cell_grid.h"
#include "map_piece.h"

/* 0x800B1274 */
MapCell *GetMapCellAtXZ(int worldX, int worldZ)
{
    uint32_t z;
    uint32_t x;
    uint32_t columnCount;
    x = (worldX + 0x8000 >> 9) - (uint32_t)g_mapCellMinX;
    columnCount = g_mapCellCountX;
    if (x >= columnCount || (z = (worldZ + 0x8000 >> 9) - (uint32_t)g_mapCellMinZ) >= g_mapCellCountZ) {
        return 0;
    }
    return g_mapCells + (columnCount * z + x);
}
