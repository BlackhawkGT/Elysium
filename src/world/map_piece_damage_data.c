#include "map_piece.h"
#include "world_functions.h"
#include "state_tables.h"

void SpawnMapPieceBrokenMapPiece(MapPiece *piece, MapPieceDef *definition);
void SpawnMapPieceCrumbleDust(MapPiece *piece, MapPieceDef *definition);
void SpawnMapPieceDebris(MapPiece *piece, MapPieceDef *definition);
void SpawnMapPieceExplosionCluster(MapPiece *piece, MapPieceDef *definition);
void DoNothing();

/* 0x800DC214 - what a map piece leaves behind when it breaks, by kind */
void (*g_mapPieceBreakEffects[])(MapPiece *piece, MapPieceDef *definition) = {
    SpawnMapPieceBrokenMapPiece,
    SpawnMapPieceCrumbleDust,
    SpawnMapPieceDebris,
    SpawnMapPieceExplosionCluster,
    DoNothing,
};
