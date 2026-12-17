#ifndef MML2_SHARUKURUSU_TARBLE_H
#define MML2_SHARUKURUSU_TARBLE_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct TarbleData {
    HitRecord hit;
    uint16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t timer;
        int16_t pitch;
    } extra;
    int16_t fallHeading;
    int16_t spin;
    int16_t wobble;
    int16_t swayAngle;
    signed char swayStep;
    uint8_t contact;
    uint8_t status;
    uint8_t bouncesLeft;
    uint8_t pose;
    uint8_t _1F;
} TarbleData;
#define TARBLE_DATA(e) ((TarbleData *)&(e)->data)

typedef struct SharukurusuData {
    struct DirectionalHitRecord *hits;
    int16_t timer;
    uint16_t armor;
    int16_t unusedSurfaceWord;
    int16_t fadeTimer;
    int16_t frameCount;
    uint8_t status;
    uint8_t tintRed;
    uint8_t tintGreen;
    uint8_t tintBlue;
    uint8_t signalBits;
    uint8_t _13[0xd];
} SharukurusuData;

#define SHARUKURUSU_DATA(e) ((SharukurusuData *)&(e)->data)

typedef struct SharukurusuVariant1Data {
    int16_t fadeTimer;
    int16_t timer;
    uint8_t flags;
    uint8_t tintRed;
    uint8_t tintGreen;
    uint8_t tintBlue;
    uint8_t _08[0x18];
} SharukurusuVariant1Data;

#define SHARUKURUSU_VARIANT_1_DATA(e) ((SharukurusuVariant1Data *)&(e)->data)
/* SharukurusuVariant1Data.flags bit: the update runs the fade-in, which clears it when done. */
#define SHARUKURUSU_VARIANT_1_FADING_IN 0x01

#endif
