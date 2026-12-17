#ifndef MML2_WORLD_MAP_DEPARTURE_H
#define MML2_WORLD_MAP_DEPARTURE_H

#include "event_scene.h"
#include "world_map.h"

typedef struct WorldMapDeparture {
    uint8_t flags;
    uint8_t location;
    uint8_t stage;
    uint8_t area;
    int16_t posX;
    int16_t posY;
    int16_t posZ;
    int16_t angle;
    int16_t scroll[2];
#if POINTERS_ARE_8_BYTES
    uint8_t actorRoom[8]; /* for the addresses in the scene's actorTimeData */
#endif
    int32_t counter;
    int32_t time;
    int32_t partTime;
    int32_t cueTime;
    WorldMapScene map;
} WorldMapDeparture;
/* WorldMapDeparture.flags bit, set for every location set but set 1: the map also shows the linked icon. */
#define WORLD_MAP_DEPARTURE_LINKED_ICON 0x80

typedef union WorldMapDepartureData {
    EventScene object;
    struct {
        uint8_t _00[offsetof(EventScene, counter) - offsetof(WorldMapDeparture, counter)];
        WorldMapDeparture data;
    } departure;
} WorldMapDepartureData;

#define WORLD_MAP_DEPARTURE(scene) (&((WorldMapDepartureData *)(scene))->departure.data)

#endif
