#ifndef MML2_BAL_KACCHE_H
#define MML2_BAL_KACCHE_H

#include "hit_record.h"
#include "scalar_types.h"

#define BAL_KACCHE_DYING 0x10

typedef struct BalKaccheData {
    HitRecord hit;
    int16_t homeX;
    int16_t homeY;
    int16_t homeZ;
    uint16_t homeHeading;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t pitch;
    int16_t damageTaken;
    int16_t targetHeading;
    uint8_t status;
    uint8_t contact;
    uint8_t areaSignal;
    uint8_t _1B[5];
} BalKaccheData;

#define BAL_KACCHE_DATA(e) ((BalKaccheData *)&(e)->data)

typedef struct BalKaccheSaulKadaData {
    HitRecord hits[2];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t slowTimer;
    uint8_t status;
    uint8_t contact;
    uint8_t _16[0xa];
} BalKaccheSaulKadaData;

#define BAL_KACCHE_SAUL_KADA_DATA(e) ((BalKaccheSaulKadaData *)&(e)->data)

#endif
