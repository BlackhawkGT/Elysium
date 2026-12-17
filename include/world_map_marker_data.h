#ifndef MML2_WORLD_MAP_MARKER_DATA_H
#define MML2_WORLD_MAP_MARKER_DATA_H

#include "pose.h"
#include "texture_coords.h"
#include "scalar_types.h"
typedef struct MapPoint {
    int16_t x;
    int16_t y;
} MapPoint;
typedef union MapPointWord {
    MapPoint point;
    uint32_t word;
} MapPointWord;
/* Where the map drawers build sprites in fast memory: the map's corner on the screen, the sprite's place on the screen
   and its texture. Most code reads the halves through their own addresses. */
#define g_mapOrigin (*(MapPointWord *)FAST_MEMORY(0x1F800110))
#define g_mapOriginWord (*(uint32_t *)FAST_MEMORY(0x1F800110))
#define g_mapOriginX (*(int16_t *)FAST_MEMORY(0x1F800110))
#define g_mapOriginY (*(int16_t *)FAST_MEMORY(0x1F800112))
#define g_mapSpritePosition (*(MapPointWord *)FAST_MEMORY(0x1F800114))
#define g_mapSpritePositionWord (*(uint32_t *)FAST_MEMORY(0x1F800114))
#define g_mapSpriteX (*(int16_t *)FAST_MEMORY(0x1F800114))
#define g_mapSpriteY (*(int16_t *)FAST_MEMORY(0x1F800116))
#define g_mapSpriteTexture (*(WorldMapMarkerUv *)FAST_MEMORY(0x1F800160))
#define g_mapSpriteV (*(uint8_t *)FAST_MEMORY(0x1F800161))
#endif
