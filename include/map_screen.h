#ifndef MML2_MAP_SCREEN_H
#define MML2_MAP_SCREEN_H

#include "scalar_types.h"

typedef struct MapScreen {
    uint8_t state;
    uint8_t layoutNumber;
    uint8_t room;
    uint8_t autoNavMarkerShown;
    uint8_t initialized;
    uint8_t scrollPlaced;
    uint8_t _06[2];
    uint8_t floor;
    uint8_t lastFloor;
    uint8_t floorCount;
    uint8_t roomNameStyle;
    int16_t scrollX;
    int16_t scrollY;
    int16_t scrollMinX;
    int16_t scrollMinY;
    int16_t scrollMaxX;
    int16_t scrollMaxY;
    int16_t windowX;
    int16_t windowY;
    int16_t windowW;
    int16_t windowH;
} MapScreen;

#define g_mapScreenState (*(MapScreen *)&g_mapScreenRuntimeState)

#include "minimap_runtime_state.h"

#endif
