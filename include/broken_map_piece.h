#ifndef MML2_BROKEN_MAP_PIECE_H
#define MML2_BROKEN_MAP_PIECE_H

#include "entity.h"
#include "libgte.h"

typedef struct BrokenMapPieceFragment {
    int16_t height, radius;
    int16_t verticalSpeed, radialSpeed;
} BrokenMapPieceFragment;

typedef struct BrokenMapPieceData {
    EntityPosition position;
    uint32_t activePieces;
    int16_t frame, cutoffY;
    uint8_t cornerSet;
    uint8_t _15[3];
    BrokenMapPieceFragment pieces[20];
} BrokenMapPieceData;

/* The owner's texture list in g_mapPieceDefs. After this header come paletteCount palette words, then textureCount
   textures (BrokenMapPieceTexture). */
typedef struct BrokenMapPieceTextures {
    uint8_t textureCount, paletteCount;
    uint16_t _02;
} BrokenMapPieceTextures;

typedef struct BrokenMapPieceTexture {
    uint16_t texture, _02, uv, _06;
} BrokenMapPieceTexture;

/* One turning step of a chunk, as the offsets of its four corners. */
typedef struct TumblingChunkFrame {
    struct {
        signed char x, y, z;
    } corners[4];
} TumblingChunkFrame;

/* What the map piece's projection keeps in fast memory, from 0x1F8000C0. */
typedef struct BrokenMapPieceDrawing {
    SVECTOR corners[4];
    VECTOR viewPosition;
    uint8_t _30[0x20];
    uint32_t screenCorners[4]; /* 0x1F800110 */
    uint8_t _60[0x40];
    union {
        uint32_t words[2];
        uint16_t corners[4];
    } uv; /* 0x1F800160 */
    uint8_t _A8[0xC];
    int depth; /* 0x1F800174 */
    union {
        uint32_t word;
        struct {
            uint16_t clut, tpage;
        } fields;
    } palette; /* 0x1F800178 */
} BrokenMapPieceDrawing;

extern TumblingChunkFrame *g_tumblingChunkCorners[4];

#define g_brokenMapPieceDrawing (*(BrokenMapPieceDrawing *)FAST_MEMORY(0x1F8000C0))

int BrokenMapPiece_DrawMapPiece(Model *self, BrokenMapPieceData *data);

#endif
