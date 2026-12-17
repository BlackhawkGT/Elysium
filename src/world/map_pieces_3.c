#include "collision_cell_tests.h"
#include "game_globals.h"
#include "map_cell_grid.h"
#include "map_piece.h"
#include "map_piece_views.h"
#include "map_streams.h"
#include "scalar_types.h"
#include "entity.h"

/* 0x80038D1C */
int *GetMapPieceWorldPosition(uint16_t id, int *count, short *pos)
{
    MapPiece *piece;
    uint32_t *entry;
    int y;

    piece = &g_mapPieces->pieces[id & MAP_ATTR_PIECE_MASK];
    entry = &g_mapPieceDefs[piece->def * 3 + 1];
    y = -((MapCellData *)g_mapCells)[g_mapCellCountX * (piece->cellZ - g_mapCellMinZ) + (piece->cellX - g_mapCellMinX)]
                .cornerHeights.heights[2] *
            16 +
        1024;
    pos[1] = y - ((piece->drawTile & 0x7f00) >> 4);
    pos[0] = (piece->cellX << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00);
    pos[2] = (piece->cellZ << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00);
    entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
    *count = entry[1] >> 16 & 0xff;
    return (int *)(g_mapPieceDefs + (entry[0] >> 16));
}

/* 0x80038BC8 */
int *GetMapCellSurfacePoint(int x, int z, int *count, ShortVector *pos)
{
    MapCellData *cell;
    MapPiece *piece;
    uint32_t *entry;
    int y;

    cell = &((MapCellData *)g_mapCells)[g_mapCellCountX * (z - g_mapCellMinZ) + (x - g_mapCellMinX)];
    piece = &g_mapPieces->pieces[cell->cell.attribute & MAP_ATTR_PIECE_MASK];
    entry = &g_mapPieceDefs[piece->def * 3 + 1];
    y = -cell->cornerHeights.heights[2] * 16 + 1024;
    pos->y = y - ((piece->drawTile & 0x7f00) >> 4);
    pos->x = ((short)x << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00);
    pos->z = ((short)z << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00);
    entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
    *count = entry[1] >> 16 & 0xff;
    return (int *)&g_mapPieceDefs[entry[0] >> 16];
}
