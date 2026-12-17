#ifndef MML2_MAP_DRAWING_WORK_H
#define MML2_MAP_DRAWING_WORK_H

#include "scalar_types.h"
#include "struct_copies.h"

/* 0x1F8001BC */
typedef struct MapPlayerProjection {
    int32_t depth; /* the nearer of the top and bottom depths; 0 during event scenes and with map flag 0x40 */
    int16_t playerTopScreenX;
    int16_t playerTopScreenY;
    int16_t playerBottomScreenX;
    int16_t playerBottomScreenY;
} MapPlayerProjection;

/* A projected point, which GPU packets take as one word. */
typedef union MapScreenPoint {
    struct {
        int16_t x, y;
    } point;
    uint32_t xy;
} MapScreenPoint;

/* 0x1F8000C0 - map geometry and the player bounds used by map pieces */
typedef struct MapDrawing {
    PaddedShortVector corners[4];
    uint8_t _020[0x30];
    MapScreenPoint screenPoints[4];
    uint8_t _060[0x18];
    uint32_t colors[4];
    uint8_t _088[0x18];
    uint32_t uvPairs[2];
    uint8_t _0A8[0x0C];
    int32_t depth;
    uint32_t clutAndTpage;
    uint32_t blend;
    uint8_t _0C0[8];
    int32_t scaleShift;
    /* These pointers are kept in g_fastMemoryPointers */
    uint32_t vertexBuffer;
    uint32_t uvBuffer;
    uint32_t colorBuffer;
    uint32_t _0D8;
    uint16_t piecesLeft;
    uint8_t meshGroupCount;
    uint8_t _0DF;
    int16_t pieceX;
    int16_t pieceY;
    int16_t pieceZ;
    uint8_t _0E6[2];
    uint32_t drawFlags;
    int32_t cameraFacingSides;
    uint32_t _0F0;
    uint32_t meshTexturePages; /* kept in g_fastMemoryPointers */
    uint8_t _0F8[4];
    MapPlayerProjection player;
    int32_t polygonDepth;
    uint8_t _10C[0x10];
    uint32_t playerBottomDepth;
    uint32_t cornersBelowPlayer;
    uint8_t _124[0xC];
    int32_t cornerDepths[4];
} MapDrawing;

#define g_mapDrawing (*(MapDrawing *)FAST_MEMORY(0x1F8000C0))
#define g_mapPlayerProjection (*(MapPlayerProjection *)FAST_MEMORY(0x1F8001BC))
/* The drawing code reads these through their own addresses. */
#define g_mapMeshGroupCount (*(uint8_t *)FAST_MEMORY(0x1F80019E))
#define g_mapMeshTexturePages (*(uint32_t **)FAST_MEMORY_POINTER(0x1F8001B4))
#define g_mapPlayerTopScreenX (*(int16_t *)FAST_MEMORY(0x1F8001C0))
#define g_mapPlayerTopScreenY (*(int16_t *)FAST_MEMORY(0x1F8001C2))
#define g_mapPlayerBottomScreenX (*(int16_t *)FAST_MEMORY(0x1F8001C4))
#define g_mapPlayerBottomScreenY (*(int16_t *)FAST_MEMORY(0x1F8001C6))
#define g_mapPlayerBottomDepth (*(uint32_t *)FAST_MEMORY(0x1F8001DC))

#endif
