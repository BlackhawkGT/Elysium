#ifndef MML2_REAVERBOTS_SMALL_H
#define MML2_REAVERBOTS_SMALL_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct GlydeTochkaData {
    HitRecord hit;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    uint8_t _0A[2];
    int16_t minHeading;
    int16_t maxHeading;
    signed char deadTargetTimer;
    signed char targetKind;
    signed char previousTargetKind;
    uint8_t ignoredEscorts;
    uint8_t unusedStartupByte;
    uint8_t status;
    uint8_t _16[2];
    struct EntityBody *arcShotTarget;
    int16_t aimPitch;
    signed char shotSide;
    uint8_t _1F;
} GlydeTochkaData;

typedef struct InmiiData {
    HitRecord hit;
    int16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t deathTimer;
        uint8_t deathTimerLow;
    } deathTimerData;
    int16_t hitHeadingCopy;
    int16_t timer;
    uint8_t _16;
    uint8_t contact;
    signed char status;
    uint8_t _19[7];
} InmiiData;

typedef struct MandomantalData {
    HitRecord hit;
    int16_t timer;
    uint8_t _0A[2];
    uint8_t contact;
    signed char status;
    uint8_t routePoint;
    uint8_t previousRoutePoint;
    uint8_t animationFrame;
    signed char phase;
    uint8_t phaseTimer;
    uint8_t _13[0xd];
} MandomantalData;

typedef struct ParabolaGunData {
    HitRecord hit;
    uint8_t hitPoint[8];
    int16_t timer;
    uint8_t mode;
    uint8_t hitCooldown;
    uint8_t smokeModelHandles[4];
    uint8_t blinkCount;
    uint8_t _19[7];
} ParabolaGunData;
#define GLYDE_TOCHKA_DATA(e) ((GlydeTochkaData *)&(e)->data)
/* GlydeTochkaData.status bit, set for the last few frames before it blows up. */
#define GLYDE_TOCHKA_NO_LOCK_ON 0x80
#define INMII_DATA(e) ((InmiiData *)&(e)->data)
/* InmiiData.status bits. */
#define INMII_NO_HIT_SPHERE 0x01
#define INMII_IGNORES_HITS 0x02
#define INMII_NO_LOCK_ON 0x80
#define MANDOMANTAL_DATA(e) ((MandomantalData *)&(e)->data)

#define PARABOLA_GUN_DATA(e) ((ParabolaGunData *)&(e)->data)

typedef struct ParabolaGunVariant1Data {
    uint8_t _00[0x10];
    struct Model *linkedModel;
    uint8_t _14[4];
    signed char blinkCount;
    uint8_t _19[7];
} ParabolaGunVariant1Data;

#endif
