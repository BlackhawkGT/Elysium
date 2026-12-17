#ifndef MML2_MAP_ROOMS_H
#define MML2_MAP_ROOMS_H

#include "scalar_types.h"

typedef struct MapScreenRoom {
    uint8_t cellX;
    uint8_t cellZ;
    uint8_t width;
    uint8_t height;
    int16_t mapX;
    int16_t mapY;
} MapScreenRoom;

typedef struct MapSpriteEntry {
    int16_t x, y;
    uint16_t uv;
    uint16_t size;
} MapSpriteEntry;
#define MAP_SPRITES_END 0x7FFF

/* An item shown on the map screen and minimap until its game flag is set. */
typedef struct MapItemMarker {
    uint16_t flag; /* game flag of the item; MAP_MARKERS_END ends the list */
    uint16_t pad;  /* always 0; nothing reads it */
    int16_t x, z;  /* where the item is, in world units */
} MapItemMarker;

#define MAP_MARKERS_END 0xFFFF

#endif
