#ifndef MML2_WORLD_MAP_SETUP_H
#define MML2_WORLD_MAP_SETUP_H

#include "entity_spawn.h"
#include "event_scene.h"
#include "world_map_departure.h"

typedef union WorldMapSetupData {
    WorldMapDeparture departure;
    struct {
        uint8_t _00[12];
        int16_t initialX;
        int16_t initialZ;
    } cursor;
} WorldMapSetupData;

typedef union WorldMapSetupScene {
    EventScene object;
    struct {
        uint8_t _00[offsetof(EventScene, counter) - offsetof(WorldMapDeparture, counter)];
        WorldMapSetupData data;
    } setup;
} WorldMapSetupScene;

#define WORLD_MAP_SETUP(scene) (&((WorldMapSetupScene *)(scene))->setup.data)

extern EntitySpawn g_worldMapCursor[1];
extern EntitySpawn g_worldMapLinkedIcon[1];
extern uintptr_t g_worldMapCameraScript[2];
extern EventStep g_worldMapTimeline[2];

#endif
