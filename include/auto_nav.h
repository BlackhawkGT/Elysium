#ifndef MML2_AUTO_NAV_H
#define MML2_AUTO_NAV_H

#include "scalar_types.h"

/* An exit from an area: where it leads and the spot the navigation arrow points at. */
typedef struct AutoNavMarker {
    /* Bits 0-11: the area it leads to (stage | area << 8). The map screen reads the top two bytes as its scroll. */
    uint32_t destination;
    int16_t x;
    int16_t z;
} AutoNavMarker;

typedef struct AutoNav {
    union {
        struct {
            uint8_t flags;
            uint8_t route;
            uint8_t stage;
            uint8_t area;
        } bytes;
        uint32_t word;
    } routeState;
    uint8_t nextMarker;
    uint8_t areaCount;
    uint8_t markerCount;
    uint8_t _07;
    uint32_t firstVisitedFlag;
    uint32_t *areas;
    uint8_t *markers; /* read as AutoNavMarker records and, on the map screen, by byte offset */
} AutoNav;
/* AutoNav.routeState.bytes.flags bits. */
#define AUTO_NAV_ROUTE_SET 0x01
/* Set on reaching the destination area; FinishAutoNav then plays the arrival sound. */
#define AUTO_NAV_ARRIVED 0x02
/* The current area has no route data. */
#define AUTO_NAV_NO_AREA_ROUTE 0x04

extern AutoNav g_autoNav;

extern uint32_t g_autoNavBestRoute[32];
extern int32_t g_autoNavBestRouteLength;

void BacktrackAutoNavRoute(void);

#endif
