#ifndef MML2_WORLD_MAP_POSITIONS_H
#define MML2_WORLD_MAP_POSITIONS_H
#include "event_scene.h"
typedef struct WorldMapPosition {
    int16_t x;
    int16_t z;
    int16_t previousX;
    int16_t previousZ;
    int16_t shiftX;
    int16_t shiftY;
} WorldMapPosition;
typedef union WorldMapPositions {
    EventScene object;
    struct {
        uint8_t _00[offsetof(EventScene, entitiesData.entities) + 32];
#if POINTERS_ARE_8_BYTES
        uint8_t addressRoom[8]; /* for the cursor's and the linked icon's addresses in WorldMapScene */
#endif
        WorldMapPosition cursor;
        uint8_t _58[4];
        WorldMapPosition linked;
    } positions;
} WorldMapPositions;
#define WORLD_MAP_POSITIONS(scene) (&((WorldMapPositions *)(scene))->positions)
#endif
