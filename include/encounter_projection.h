#ifndef MML2_ENCOUNTER_PROJECTION_H
#define MML2_ENCOUNTER_PROJECTION_H

#include "libgte.h"
#include "spawn_track.h"

typedef struct SpawnScreenPoint {
    uint16_t x;
    uint16_t y;
} SpawnScreenPoint;

typedef struct SpawnProjectionWork {
    SVECTOR position;
    SpawnScreenPoint screen;
} SpawnProjectionWork;

/* The encounter updater and its visibility check share this data in fast memory. */
#define g_spawnProjectionWork (*(SpawnProjectionWork *)FAST_MEMORY(0x1F800120))
/* The visibility check reads the screen point through its own address. */
#define g_spawnScreenPoint (*(SpawnScreenPoint *)FAST_MEMORY(0x1F800128))

int IsSpawnLeftBehind(unsigned char *entity, SpawnTrack *entry, unsigned limit, int reset);

#endif
