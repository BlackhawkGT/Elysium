#include "map_piece_data.h"
#include "map_cell_flags.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"

/* 0x80038EF0 */
void SetMapPieceFlagBit(unsigned int piece, int on)
{
    /* Some callers pass a full map-cell attribute word. */
    MapPiece *mapPiece;
    mapPiece = &g_mapPieces->pieces[piece & MAP_ATTR_PIECE_MASK];
    if (on == 0) {
        mapPiece->state &= 0xfb;
        return;
    }
    mapPiece->state |= 4;
}

/* 0x80038E70 */
void SetMapPieceFlag(uint16_t piece, int on)
{
    MapPiece *mapPiece;
    mapPiece = &g_mapPieces->pieces[piece & MAP_ATTR_PIECE_MASK];
    if ((MAP_PIECE_DEF(mapPiece->def)->attributes.parts.flags & 1) != 0) {
        if (on == 0) {
            mapPiece->state &= 0xfe;
            return;
        }
        mapPiece->state |= 1;
    }
}

/* 0x8003901C */
void SetMapCellAttributes(int cellX, int cellZ, uint32_t texture, uint32_t upperBits)
{
    MapCell *cell;
    uint32_t attribute;
    int cellIndex;
    cellIndex = (uint32_t)g_mapCellCountX * ((uint32_t)cellZ - g_mapCellMinZ) + ((uint32_t)cellX - g_mapCellMinX);
    cell = &g_mapCells[cellIndex];
    attribute = cell->attribute;
    if ((attribute & 0x8000) != 0 && (attribute & 0x4000) != 0) {
        if ((int)texture >= 0) {
            cell->attribute = (attribute & ~0x1fu) | (texture & 0x1f);
        }
        if ((int)upperBits >= 0) {
            cell->attribute = (cell->attribute & ~0xc0u) | ((upperBits << 6) & 0xc0);
        }
    }
}

/* 0x80038F34 */
uint32_t SetMapCellPieceFlagBit(int cellX, int cellZ)
{
    uint32_t attribute;
    MapPiece *mapPiece;
    uint32_t cellIndex;
    uint32_t state;
    cellIndex = g_mapCellCountX * ((uint32_t)cellZ - g_mapCellMinZ) + ((uint32_t)cellX - g_mapCellMinX);
    attribute = g_mapCells[cellIndex].attribute;
    mapPiece = &g_mapPieces->pieces[attribute & MAP_ATTR_PIECE_MASK];
    state = mapPiece->state | 4;
    mapPiece->state = state;
    return state;
}

/* 0x80038FA8 */
uint32_t ClearMapCellPieceFlagBit(int cellX, int cellZ)
{
    uint32_t attribute;
    MapPiece *mapPiece;
    uint32_t cellIndex;
    uint32_t state;
    cellIndex = g_mapCellCountX * ((uint32_t)cellZ - g_mapCellMinZ) + ((uint32_t)cellX - g_mapCellMinX);
    attribute = g_mapCells[cellIndex].attribute;
    mapPiece = &g_mapPieces->pieces[attribute & MAP_ATTR_PIECE_MASK];
    state = mapPiece->state & 0xfb;
    mapPiece->state = state;
    return state;
}
