#include "map_piece.h"

/* 0x80045CEC */
int GetMapCellZone(EntityPosition *position)
{
    MapCell *cell;
    int row;
    int column;
    uint8_t *zones = g_cellZones;

    if (zones != 0) {
        row = (position->z.parts.units + 0x8000 >> 9) - g_mapCellMinZ;
        column = (position->x.parts.units + 0x8000 >> 9) - g_mapCellMinX;
        cell = g_mapCells + (g_mapCellCountX * row + column);
        if ((int16_t)cell->attribute < 0 && (short)((int16_t)cell->attribute & 0x4000) != 0) {
            return zones[(int16_t)cell->attribute & 0x1f];
        }
    }
    return -1;
}
