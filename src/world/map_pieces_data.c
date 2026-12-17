#include "map_piece.h"
#include "world_functions.h"
#include "scalar_types.h"

void ApplyDamageWithOneBreakpoint(MapPiece *piece, MapPieceDef *definition, uint32_t *pendingHit);
void ApplyDamageWithTwoBreakpoints(MapPiece *piece, MapPieceDef *definition, uint32_t *pendingHit);
void ApplyDamageWithThreeBreakpoints(MapPiece *piece, MapPieceDef *definition, uint32_t *pendingHit);

/* 0x800DC208 */
void (*g_mapPieceDamageHandlers[3])(struct MapPiece *, struct MapPieceDef *, uint32_t *) = {
    ApplyDamageWithOneBreakpoint,
    ApplyDamageWithTwoBreakpoints,
    ApplyDamageWithThreeBreakpoints,
};

/* 0x800E0A30 */
uint32_t g_mapPieceHitQueue[64] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E0B30 */
uint16_t g_mapPieceHitCount = 0;

/* 0x800E0B34 */
uint16_t g_mapPieceHitCountPadding[6] = { 0, 0, 0, 0, 0, 0 };

/* 0x800E0B40 */
uint16_t g_mapPieceDamage[64] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800E0BC0 */
uint16_t g_mapPieceGroupDamage[64] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
