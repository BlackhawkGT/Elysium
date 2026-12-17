#ifndef MML2_GANBURI_H
#define MML2_GANBURI_H

#include "scalar_types.h"
#include "hit_record.h"

struct Unit;

typedef struct GanburiData {
    uint8_t _00[4];
    union {
        int16_t deathTimer;
        uint8_t deathTimerLow;
    } deathTimerData;
    uint8_t _06[2];
    HitRecord hit;
    uint8_t flags;
    uint8_t bobAngle;
    int16_t restY;
    uint8_t limbs;
    uint8_t limbsReadyToReturn;
    uint8_t limbsSeen;
    uint8_t _17;
    struct Unit *units[2];
} GanburiData;

#define GANBURI_DATA(e) ((GanburiData *)&(e)->data)

#endif
