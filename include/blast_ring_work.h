#ifndef MML2_BLAST_RING_WORK_H
#define MML2_BLAST_RING_WORK_H

#include "entity.h"

typedef struct BlastRingWork {
    SceneObject *owner;
    int16_t radius, height;
    uint32_t color;
    signed char phase;
    uint8_t unused[3];
} BlastRingWork;

typedef struct BlastScriptStep {
    signed char variant;
    uint8_t setting;
    int16_t delay;
} BlastScriptStep;

#endif
