#ifndef MML2_WORLD_MAP_WORK_VIEW_H
#define MML2_WORLD_MAP_WORK_VIEW_H
#include "event_scene.h"
#include "world_map.h"
typedef struct WorldMapWork {
    uint8_t flags;
    uint8_t _01[15];
#if POINTERS_ARE_8_BYTES
    uint8_t actorRoom[8]; /* for the addresses in the scene's actorTimeData */
#endif
    int32_t counter;
    int32_t time;
    int32_t partTime;
    int32_t cueTime;
    WorldMapScene map;
} WorldMapWork;
typedef union WorldMapWorkData {
    EventScene object;
    struct {
        uint8_t _00[offsetof(EventScene, counter) - offsetof(WorldMapWork, counter)];
        WorldMapWork state;
    } work;
} WorldMapWorkData;
#define WORLD_MAP_WORK(scene) (&((WorldMapWorkData *)(scene))->work.state)
#endif
