#ifndef MML2_STAGE_SPAWN_RECORD_VIEWS_H
#define MML2_STAGE_SPAWN_RECORD_VIEWS_H

#include "entity_spawn.h"

typedef union FlaggedEntitySpawnWords {
    FlaggedEntitySpawn object;
    struct {
        uint32_t flagsWord;
        uint32_t typeWord;
        uint32_t spawnSettings;
    } words;
} FlaggedEntitySpawnWords;

#endif
