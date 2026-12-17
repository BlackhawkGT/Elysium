#ifndef MML2_KONI_H
#define MML2_KONI_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct KoniData {
    HitRecord hit;
    uint8_t *target;
    union {
        struct {
            int16_t homeZ;
            int16_t homeX;
        } home;
        struct {
            int16_t timer;
            int16_t targetHeading;
        } extra;
    } homeZData;
    int16_t damageTaken;
    uint16_t nearbyLink;
    int16_t spin;
    signed char hopTimer;
    signed char hopCount;
    uint8_t wallHits;
    uint8_t status;
    uint8_t unusedStartupByte;
    uint8_t _1B[5];
} KoniData;
#define KONI_DATA(e) ((KoniData *)&(e)->data)

#endif
