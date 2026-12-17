#ifndef MML2_MAP_PIECE_DRAWING_H
#define MML2_MAP_PIECE_DRAWING_H

#include "map_drawing_work.h"

#include "map_piece.h"
#include "map_streams.h"

typedef union MeshHeader {
    uint32_t w;
    uint8_t b[4];
    struct {
        uint16_t offsetWords;
        uint16_t flags;
    } reference;
    struct {
        uint8_t groupCount;
        uint8_t texturePageCount;
        uint8_t scaleShift;
        uint8_t _3;
    } counts;
} MeshHeader;
#define g_mapPiecesLeft (*(uint16_t *)FAST_MEMORY(0x1F80019C))
/* MapPiece.state bits for the detail level the piece is drawn at, set from its depth each frame. */
#define MAP_PIECE_HIGH_DETAIL 0x20
#define MAP_PIECE_MEDIUM_DETAIL 0x40
#define MAP_PIECE_LOW_DETAIL 0x80
#define MAP_MESH_VARIANT(f) (((f) & MAP_PIECE_HIGH_DETAIL) ? 0 : (((f) & MAP_PIECE_MEDIUM_DETAIL) ? 1 : 2))

void DrawVisibleMapPieces(void);
void DrawVisibleMapPiecesFogged(void);
void DrawVisibleMapPiecesNoTiles(void);
void DrawVisibleMapPiecesFoggedColorAdjusted(void);
void DrawMapGeometry(void);

/* The map's geometry and map piece drawers, picked by the low two bits of g_mapFlags. */
extern void (*g_mapGeometryDrawers[4])(void);
extern void (*g_mapPieceDrawers[4])(void);

void DrawMapPolygonList(uint32_t *strips);
void DrawMapPolygonListNoTiles(uint32_t *strips);
void DrawMapPolygonListFogged(uint32_t *strips);
void DrawMapPolygonListFoggedColorAdjusted(uint32_t *strips);
void DrawMapMesh(uint32_t *strips);
void DrawMapMeshNoTiles(uint32_t *strips);
void DrawFoggedMapMesh(uint32_t *strips);
void DrawFoggedMapMeshColorAdjusted(uint32_t *strips);

#endif
