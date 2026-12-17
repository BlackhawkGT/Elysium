#ifndef MML2_HIT_RECORD_H
#define MML2_HIT_RECORD_H

#include "scalar_types.h"

typedef struct HitRecord {
    uint32_t flags;
    int16_t x;
    int16_t z;
} HitRecord;

#define HIT_RECORD_DATA(e) ((HitRecord *)&(e)->data)

/* A hit record whose sphere asks for the attacker's direction (HIT_RECORD_ATTACKER_DIRECTION). The hit test writes
   the direction and distance the hit came from right after the record. */
typedef struct DirectionalHitRecord {
    HitRecord record;
    int16_t heading;
    int16_t distance;
    uint8_t unused[4];
} DirectionalHitRecord;

#endif
