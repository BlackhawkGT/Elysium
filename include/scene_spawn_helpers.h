#ifndef MML2_SCENE_SPAWN_HELPERS_H
#define MML2_SCENE_SPAWN_HELPERS_H

#include "entity_spawn.h"
#include "scene_event_helpers.h"

typedef union SmallEntityPlacementData {
    SmallEntity object;
    struct {
        uint8_t _00[offsetof(SmallEntity, position.x)];
        PositionSpot position;
    } spawn;
} SmallEntityPlacementData;

extern EntitySpawn g_stage03EventSnowstormOverlay[1];

#endif
