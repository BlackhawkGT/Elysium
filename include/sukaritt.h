#ifndef MML2_SUKARITT_H
#define MML2_SUKARITT_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct SukarittData {
    HitRecord hit;
    uint16_t hitHeading;
    uint8_t _0A[6];
#if POINTERS_ARE_8_BYTES
    uint8_t faceRoom[0x10]; /* the room a talking Shu's face takes */
#endif
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t savedHeading;
    uint8_t status;
    uint8_t contact;
    uint16_t sweepAngle;
    int16_t testX;
    int16_t testZ;
    uint8_t modelBelow;
    uint8_t sequenceStep;
    uint16_t startHeading;
} SukarittData;

#define SUKARITT_DATA(e) ((SukarittData *)&(e)->data)

#endif
