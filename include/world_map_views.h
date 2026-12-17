#ifndef MML2_WORLD_MAP_VIEWS_H
#define MML2_WORLD_MAP_VIEWS_H
#include "event_scene.h"
#include "world_map.h"
typedef union WorldMapSceneData {
    EventScene object;
    struct {
        uint8_t _00[offsetof(EventScene, entitiesData.entities)];
        WorldMapScene map;
    } world;
} WorldMapSceneData;
#define WORLD_MAP(scene) (&((WorldMapSceneData *)(scene))->world.map)
#endif
