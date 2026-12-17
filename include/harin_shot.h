#ifndef MML2_HARIN_SHOT_H
#define MML2_HARIN_SHOT_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct HarinShotData {
    uint8_t _00[8];
    HitRecord hit;
    uint8_t _10[0x10];
} HarinShotData;
#define HARIN_SHOT_DATA(e) ((HarinShotData *)&(e)->data)

#endif
