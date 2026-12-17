#ifndef MML2_MINIMAP_RUNTIME_STATE_H
#define MML2_MINIMAP_RUNTIME_STATE_H

#include "scalar_types.h"

typedef struct Minimap {
    union {
        uint32_t word;
        struct {
            uint8_t flags;
            uint8_t layoutNumber;
            uint8_t room;
            uint8_t _03;
        } bytes;
    } flags;
    union {
        uint32_t word;
        struct {
            uint8_t initialized;
            uint8_t _05[2];
            uint8_t state; /* 0 hidden, 1 sliding in, 2 shown, 3 sliding out (UpdateMinimapSlide) */
        } bytes;
    } startup;
    union {
        uint32_t word;
        struct {
            int16_t x; /* left edge on the screen */
            uint16_t visitStart;
        } halves;
    } position;
    union {
        uint32_t word;
        struct {
            int16_t x;
            int16_t z;
        } halves;
    } entrance;
    union {
        uint32_t word;
        int16_t heading;
    } areaEntranceHeading;
    uint32_t unusedAreaEntranceValue;
    union {
        uint32_t word;
        uint8_t areaEntranceMarkerShown;
        uint8_t mapGroup; /* which group of rooms, for stages drawn from g_commonMapRooms */
        uint8_t textureV; /* the floor's texture row, for Manda Ruins */
    } stage;
} Minimap;

typedef union MapScreenFloor {
    uint32_t word;
    struct {
        uint8_t floor;
        uint8_t _09[2];
        uint8_t roomNameStyle;
    } bytes;
} MapScreenFloor;

typedef struct MapScreenRuntimeState {
    uint32_t state;
    uint32_t initialized;
    MapScreenFloor floor;
    uint32_t scroll;
    uint32_t scrollMinX;
    uint32_t scrollMaxX;
    uint32_t windowRect;
    uint32_t windowW;
    uint8_t *selectedMarker;
    uint8_t *autoNavMarker;
    uint32_t unusedMapMarkerValue;
} MapScreenRuntimeState;

extern Minimap g_minimapRuntimeState;
extern MapScreenRuntimeState g_mapScreenRuntimeState;

#endif
