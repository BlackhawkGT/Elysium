#ifndef MML2_WOLFON_H
#define MML2_WOLFON_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct WolfonSaulKadaData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    int16_t homeX;
    int16_t homeZ;
    int16_t homeHeading;
    int16_t targetHeading;
    int16_t savedHeading;
    uint16_t link;
    uint8_t status;
    uint8_t wallHit;
    uint8_t defeated;
    uint8_t guardSide;
} WolfonSaulKadaData;

typedef struct WolfonVariant1Data {
    uint8_t _00[8];
    uint8_t animating;
    uint8_t castsShadow;
    signed char hopStep;
    uint8_t _0B[0x15];
} WolfonVariant1Data;

typedef struct WolfonData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    int32_t playerDistance;
    int16_t savedHeading;
    int16_t timer;
    int16_t lungeTimer;
    uint8_t status;
    uint8_t wallHit;
    signed char leapSide;
    uint8_t sequenceStep;
    uint8_t hopCount;
    uint8_t defeated;
} WolfonData;

#define WOLFON_DATA(e) ((WolfonData *)&(e)->data)

#define WOLFON_SAUL_KADA_DATA(e) ((WolfonSaulKadaData *)&(e)->data)

#define WOLFON_VARIANT_1_DATA(e) ((WolfonVariant1Data *)&(e)->data)

#endif
