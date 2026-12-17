#ifndef MML2_BACKGROUND_LAYER_DATA_H
#define MML2_BACKGROUND_LAYER_DATA_H

#include "scalar_types.h"

typedef struct BackgroundLayerSettings {
    uint8_t flags;     /* 1 = moves, 2 = drawn, as in BackgroundLayer.flags */
    signed char style; /* 1 = own speed, 2 = curved, 4 = ignores the camera's drift, as in BackgroundLayer.style */
    int16_t columns;
    int16_t rows;
    uint16_t tpage;          /* low bits of the 0xE1 draw-mode word */
    uint16_t texturePage;    /* shifted << 14 into each tile's texture word */
    int16_t speedX;          /* BackgroundLayer.speed[0] */
    int16_t heading;         /* also the starting x (<< 16) of a moving layer */
    int16_t height;          /* screen y; also the starting y (<< 16) */
    uint32_t color;          /* sprite color; the top byte is the ordering-table layer */
    uint8_t semiTransparent; /* shifted << 25 into the command word's semi-transparency bit */
    uint8_t blendMode;
    uint16_t unused[5];
} BackgroundLayerSettings; /* 0x20 bytes, followed by the tile map */

/* Tile maps hold one word per 32x32 tile, row by row. Each word has the tile's texture position (u, v) in its low
   half and the palette in its high half. The drawing code skips a tile whose texture position is 0, 0. */
#define BG_TILE(u, v, clut) ((uint32_t)(clut) << 16 | (v) << 8 | (u))
#define BG_NO_TILE(clut) ((uint32_t)(clut) << 16)

typedef struct BackgroundLayer80x48 {
    BackgroundLayerSettings settings;
    uint32_t tiles[48][80];
} BackgroundLayer80x48;

typedef struct BackgroundLayer72x48 {
    BackgroundLayerSettings settings;
    uint32_t tiles[48][72];
} BackgroundLayer72x48;

typedef struct BackgroundLayer24x32 {
    BackgroundLayerSettings settings;
    uint32_t tiles[32][24];
} BackgroundLayer24x32;

#endif
