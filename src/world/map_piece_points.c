#include "map_piece.h"
#include "map_piece_views.h"
#include "map_streams.h"
#include "world_functions.h"

/* 0x800BF6E8 */
void GetMapPiecePointPosition(MapPiece *piece, MapPieceDef *definition, short *position, int *width, int *height)
{
    uint32_t scaleShift;
    uint32_t *entry;
    int16_t y;
    uint16_t offset;
    int x;
    int z;
    MapCellData *cell;
    scaleShift = ((definition->attributes.parts.flags & 0xc) >> 2) + 2;
    cell =
        (MapCellData *)g_mapCells + (g_mapCellCountX * (piece->cellZ - g_mapCellMinZ) + (piece->cellX - g_mapCellMinX));
    y = -cell->cornerHeights.heights[2] * 16 + 1024;
    y -= (piece->drawTile & 0x7f00) >> 4;
    y += definition->attributes.parts.pointOffset[1] << scaleShift;
    entry = &g_mapPieceDefs[piece->def * 3 + 1];
    position[1] = y;
    x = (piece->cellX << 9) - 0x8000;
    offset = definition->attributes.parts.pointOffset[0] << scaleShift;
    position[0] = x + ((entry[1] & 0x10000000) ? offset + 0x200 : offset + 0x100);
    z = (piece->cellZ << 9) - 0x8000;
    offset = definition->attributes.parts.pointOffset[2] << scaleShift;
    position[2] = z + ((entry[1] & 0x20000000) ? offset + 0x200 : offset + 0x100);
    position[3] = 0;
    *width = (definition->meshData.fragments.radius << scaleShift) & 0x7fff;
    *height = (definition->meshData.fragments.spread << scaleShift) & 0x7fff;
}
