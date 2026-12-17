#include "map_piece_data.h"
#include "map_render_state.h"
#include "map_piece_functions.h"
#include "game_globals.h"
#include "map_piece.h"
#include "scalar_types.h"

/* 0x800BFF94 */
uint32_t GetMapPieceDefinitionWord(uint32_t cell)
{
    MapPiece *piece;
    uint32_t *entry;
    uint32_t value;
    if ((g_mapFlags & MAP_HAS_PIECES) == 0 || (cell & (MAP_ATTR_PIECE | MAP_ATTR_NOT_PIECE)) != MAP_ATTR_PIECE) {
        return 0;
    }
    piece = &g_mapPieces->pieces[cell & MAP_ATTR_PIECE_MASK];
    entry = &g_mapPieceDefs[piece->def * 3 + 1];
    value = *entry;
    /* The return value places health in the upper half. */
    value = (value << 16) | (value >> 16);
    return value;
}

/* 0x800C000C */
int GetMapCellPieceFlags(uint32_t cell)
{
    MapPiece *piece;
    if ((cell & MAP_ATTR_PIECE) && !(cell & MAP_ATTR_NOT_PIECE)) {
        piece = &g_mapPieces->pieces[cell & MAP_ATTR_PIECE_MASK];
        return piece->state & 3;
    }
    return -1;
}
