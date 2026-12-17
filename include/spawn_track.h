#ifndef MML2_SPAWN_TRACK_H
#define MML2_SPAWN_TRACK_H

#include "entity.h"
#include "scalar_types.h"

typedef struct SpawnTrack {
    uint8_t poolAndKind;
    uint8_t slot;
    union {
        int16_t stageFlag;
        int16_t framesLeft;
    } stageFlagData;
} SpawnTrack;

extern SpawnTrack g_spawnTracks[64];
extern int32_t g_usedSpawnTracks[2];
uint32_t UntrackSpawn(Actor *self);

#endif
