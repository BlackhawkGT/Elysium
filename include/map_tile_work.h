#ifndef MML2_MAP_TILE_WORK_H
#define MML2_MAP_TILE_WORK_H

#include "scalar_types.h"
#include "map_render_state.h"
#include "struct_copies.h"

typedef struct CornerUvOrder {
    uint8_t indices[4];
} CornerUvOrder;

typedef union MapTileCornerIndices {
    uint32_t word;
    CornerUvOrder corners;
} MapTileCornerIndices;

typedef union MapTileCornerShades {
    uint32_t word;
    uint8_t corners[4];
} MapTileCornerShades;

typedef struct TileDrawWork {
    /* The second transform reads the tenth vector and discards its result. */
    PaddedShortVector v[10];
    uint32_t pt[10];
    uint32_t col[10];
    uint16_t uv[10];
    int32_t z;
    uint16_t clut;
    uint16_t tpage;
    uint32_t blend;
    MapTileCornerIndices splitCorners;
    MapTileCornerIndices cornerOrder;
    uint8_t _0C8[12];
    uint8_t cornerOrderIndex;
    uint8_t _0D5[3];
    MapTileCornerShades cellCornerShades;
    uint32_t tileUvs[2];
    uint16_t quadrantUvs[4][4];
    int32_t screenArea;
    uint8_t _108[12];
    int16_t screenX;
    uint16_t averageScreenY;
    uint8_t _118[4];
    uint32_t quadrant;
    uint32_t quadrantTexture;
    uint32_t quadrantUvBase;
    int32_t firstWinding;
    int32_t secondWinding;
    int32_t zz[4];
} TileDrawWork;

typedef struct MapTileFastMemory {
    uint8_t _prefix[0xC0];
    TileDrawWork tile;
} MapTileFastMemory;

typedef union TileDrawWorkWords {
    TileDrawWork tile;
    uint32_t words[sizeof(TileDrawWork) / sizeof(uint32_t)];
    /* The corner colors (col) one byte at a time. */
    struct {
        uint8_t _00[0x78];
        struct {
            uint8_t red, green, blue, code;
        } colors[10];
    } colorBytes;
} TileDrawWorkWords;

enum {
    TILE_COLOR_WORD = offsetof(TileDrawWork, col) / sizeof(uint32_t),
    TILE_CORNER_UV_OFFSET = offsetof(MapTileFastMemory, tile.tileUvs),
    TILE_QUADRANT_UV_OFFSET = offsetof(MapTileFastMemory, tile.quadrantUvs)
};

typedef struct MapTilePacketVertex {
    uint32_t color;
    uint32_t xy;
    uint32_t uv;
} MapTilePacketVertex;

typedef struct MapTileQuadPacket {
    uint32_t tag;
    MapTilePacketVertex vertex[4];
} MapTileQuadPacket;

typedef struct MapTileTrianglePacket {
    uint32_t tag;
    MapTilePacketVertex vertex[3];
} MapTileTrianglePacket;

typedef struct MapTileFogLevel {
    uint16_t clutOffset;
    uint16_t tpage;
} MapTileFogLevel;

extern MapTileCornerIndices g_tileCornerOrders[16];
extern MapTileCornerIndices g_subtileCornerOrders[4];
extern MapTileCornerIndices g_splitTileQuadCorners[4];
extern MapTileCornerIndices g_splitTileTriangleCorners[4];

#define g_mapTileWork ((TileDrawWork *)FAST_MEMORY(0x1F8000C0))
#define polygonUvs (((MapTileFastMemory *)FAST_MEMORY(0x1F800000))->tile.uv)
/* polygonUvs one byte at a time: [corner][0] is u, [corner][1] is v. */
#define polygonUvBytes ((uint8_t(*)[2])polygonUvs)
#define MAP_ATTR_TRIANGLE 0x1000
#define GPU_GOURAUD_TEXTURED_QUAD_COLOR 0x3C000000u
#define GPU_GOURAUD_TEXTURED_TRIANGLE_COLOR 0x34000000u

void SplitNearMapTile(void);
void DrawFarMapTile(int x, int y, short attr);
void DrawNearMapTile(int x, int y, short attr);

#endif
