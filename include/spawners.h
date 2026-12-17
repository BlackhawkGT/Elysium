#ifndef MML2_SPAWNERS_H
#define MML2_SPAWNERS_H

#include "scalar_types.h"
#include "struct_copies.h"

#define SPAWNER_GROUP_OUT 0x80

typedef struct Spawner {
    union {
        struct {
            uint8_t flags;
            uint8_t kind;
            union {
                struct {
                    uint8_t state;
                    uint8_t step;
                } bytes;
                uint16_t stateAndStep;
            } stateData;
        } bytes;
        uint32_t header;
    } flagData;
    PaddedShortVector position;
    int16_t pitch;
    int16_t heading;
    int16_t _10;
    int16_t spawnHeading;
    union {
        struct {
            uint8_t triggerList; /* which of g_stageSpawnTriggers a trigger spawner watches */
            signed char group;
            uint8_t liveCount;
            uint8_t lostOne;
        } group;
        uint32_t counters;
    } population;
    signed char lastCell[2];
    int16_t formationTimer;
    uint8_t stepCount;
    uint8_t chanceLevel;
    uint8_t chanceStep;
    uint8_t _1F;
} Spawner;

typedef struct SpawnerPool {
    Spawner groups[3];
} SpawnerPool;

/* The g_spawners group that runs each kind of spawner, or 0xff (negative as a signed byte) when the stage has none. */
typedef union SpawnerByKind {
    struct {
        uint8_t trigger;
        uint8_t encounter;
        uint8_t counting;
        uint8_t _3;
    } kind;
    uint8_t index[4];
    uint32_t all;
} SpawnerByKind;

#endif
