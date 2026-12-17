#ifndef MML2_WORLD_MAP_LOCATIONS_H
#define MML2_WORLD_MAP_LOCATIONS_H
#include "scalar_types.h"
typedef struct WorldMapLocation {
    uint8_t stage;
    uint8_t area;
    int16_t mapX;
    int16_t mapY;
    int16_t cursorHeading;
    int16_t arrivalX;
    int16_t arrivalY;
    int16_t arrivalZ;
    uint16_t arrivalHeading;
} WorldMapLocation;
extern WorldMapLocation **g_worldMapLocations[19];
#endif
