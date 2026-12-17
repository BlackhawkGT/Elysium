#ifndef MML2_APPO_AND_DAH_SCENE_UPDATES_H
#define MML2_APPO_AND_DAH_SCENE_UPDATES_H

#include "entity.h"
#include "state_tables.h"

typedef struct AppoAndDahSceneUpdateData {
    uint8_t animationFlags;
    uint8_t animationFrame;
    uint8_t _02[3];
    signed char lastCueTime;
    uint8_t _06[26];
} AppoAndDahSceneUpdateData;

extern ActorSceneFunc g_appoAndDahFirstTwinScenes[1];
extern ActorSceneFunc g_appoAndDahSecondTwinScenes[1];
extern ActorSceneFunc g_appoAndDahVariant2Scenes[1];

#endif
