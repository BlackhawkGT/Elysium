#ifndef MML2_COMPACT_SCENE_WORK_H
#define MML2_COMPACT_SCENE_WORK_H

#include "entity.h"
#include "scalar_types.h"

typedef struct KeyModelSpawnerWork {
    EntityBody *model;
    uint16_t unused;
    uint8_t lastSpot;
    uint8_t spare;
} KeyModelSpawnerWork;

#define KEY_MODEL_SPAWNER_WORK(e) ((KeyModelSpawnerWork *)&((SmallEntity *)(e))->position)

typedef struct FogFaderWork {
    uint32_t unused;
    int16_t level;
    int16_t spare;
    Actor *source;
} FogFaderWork;

typedef struct MammooSpawnerWork {
    uint16_t timer;
    uint16_t delayIndex;
    uint32_t unused;
} MammooSpawnerWork;

typedef struct SceneSpriteKeyframeWork {
    uint32_t unused[2];
    uint16_t framesLeft;
    uint16_t size;
    uint8_t frame;
    uint8_t angle;
    uint8_t spare[2];
} SceneSpriteKeyframeWork;

#endif
