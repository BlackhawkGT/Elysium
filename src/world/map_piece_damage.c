#include "map_piece.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800BF480 */
void ApplyDamageWithOneBreakpoint(MapPiece *piece, MapPieceDef *definition, uint32_t *pendingHit)
{
    piece->life -= (short)(*pendingHit >> 16);
    *pendingHit &= 0xffff;
    if (piece->life < 0) {
        piece->state = piece->state & 0xfc | 1;
        g_mapPieceBreakEffects[MAP_PIECE_DEF_DATA(definition)->breaking.breakEffect & 0xf](piece, definition);
    }
}

/* 0x800BF500 */
void ApplyDamageWithTwoBreakpoints(MapPiece *piece, MapPieceDef *definition, uint32_t *pendingHit)
{
    piece->life -= (short)(*pendingHit >> 16);
    *pendingHit &= 0xffff;
    if (piece->life < 0 && (piece->state & 3) < 2) {
        piece->state = piece->state & 0xfc | 2;
        g_mapPieceBreakEffects[MAP_PIECE_DEF_DATA(definition)->breaking.breakEffect & 0xf](piece, definition);
        return;
    }
    if (piece->life < definition->life >> 1 && (piece->state & 3) < 1) {
        piece->state = piece->state & 0xfc | 1;
        g_mapPieceBreakEffects[MAP_PIECE_DEF_DATA(definition)->breaking.breakEffect & 0xf](piece, definition);
    }
}
