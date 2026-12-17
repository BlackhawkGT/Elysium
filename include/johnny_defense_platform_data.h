#ifndef MML2_JOHNNY_DEFENSE_PLATFORM_DATA_H
#define MML2_JOHNNY_DEFENSE_PLATFORM_DATA_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct JohnnyDefensePlatformData {
    HitRecord hit;
    union {
        uint32_t secondHit;
        int16_t secondHitHeading;
    } secondHitData;
    uint8_t _0C[4];
    int16_t goalX;
    int16_t goalZ;
    uint8_t routePoint;
    uint8_t previousRoutePoint;
    uint8_t status;
    signed char nextStep;
    uint8_t target;
    uint8_t contact;
    uint8_t animationFrame;
    uint8_t frameCount;
    uint8_t objectIndex;
    uint8_t smoking;
    uint8_t offScreenTimer;
    uint8_t waitTimer;
} JohnnyDefensePlatformData;

#define JOHNNY_DEFENSE_PLATFORM_DATA(e) ((JohnnyDefensePlatformData *)&(e)->data)

/* JohnnyDefensePlatformData.status bits. */
#define JOHNNY_DEFENSE_PLATFORM_BOUNCES 0x01
#define JOHNNY_DEFENSE_PLATFORM_NO_HIT_SPHERE 0x04
#define JOHNNY_DEFENSE_PLATFORM_IGNORES_HITS 0x10
/* Set while it carries a model; it has no collision body then. */
#define JOHNNY_DEFENSE_PLATFORM_CARRYING 0x40

#endif
