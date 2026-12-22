#ifndef MML2_JAKKO_STAGE00_H
#define MML2_JAKKO_STAGE00_H

#include "hit_record.h"
#include "state_tables.h"

typedef struct Stage00MiniatureData {
    HitRecord hit;
    int16_t aimHeading;
    int16_t aimPitch;
} Stage00MiniatureData;
#define STAGE00_MINIATURE_DATA(e) ((Stage00MiniatureData *)&(e)->data)

extern ActorFunc g_stage00MiniatureStates[7];

#endif
