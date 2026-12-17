#ifndef MML2_MINIMAP_TILES_H
#define MML2_MINIMAP_TILES_H

#include "scalar_types.h"
#include "world_map_marker_data.h"

typedef union MinimapTileUv {
    struct {
        uint8_t u, v;
    } components;
    uint16_t pair;
} MinimapTileUv;

typedef struct TileSpritePacket {
    uint32_t tag;
    uint32_t color;
    uint32_t xy;
    uint32_t uv;
    uint32_t wh;
} TileSpritePacket;

#define g_minimapTileUv (*(MinimapTileUv *)FAST_MEMORY(0x1F800162))
#define g_minimapTileU (*(uint8_t *)FAST_MEMORY(0x1F800162))
#define g_minimapTileV (*(uint8_t *)FAST_MEMORY(0x1F800163))

typedef struct MinimapLayout {
    int16_t x;
    int16_t y;
    int16_t ox;
    int16_t oz;
} MinimapLayout;

extern MinimapLayout g_stage59To5BMinimaps[3];

#endif
