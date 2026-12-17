#ifndef MML2_APPO_AND_DAH_H
#define MML2_APPO_AND_DAH_H

#include "scalar_types.h"
#include "collision_shape.h"
#include "hit_record.h"

typedef struct AppoAndDahEscortRoutePoint {
    int16_t x[2];
    int16_t z[2];
    signed char mask;
    uint8_t next[5];
} AppoAndDahEscortRoutePoint;

/* One point of the Calbania Plains route that data->routeData.route points to. It holds x and z for
   Appo (variant 0) and Dah (variant 1), then mask and the points that can come next. */
typedef struct AppoAndDahCalbaniaRoutePoint {
    int16_t x[2];
    int16_t z[2];
    signed char mask;
    uint8_t next[3];
} AppoAndDahCalbaniaRoutePoint;

extern AppoAndDahEscortRoutePoint g_appoAndDahEscortRoute[14];
extern CollisionShape g_appoAndDahEvent1FCollisionShape;

typedef struct AppoAndDahData {
    union {
        HitRecord hit;
        struct {
            uint8_t animationFlags;
            uint8_t animationFrame;
            uint8_t _02;
            uint8_t partCycle;
            uint8_t partCycleDelay;
        } animation;
    } hitData;
    uint16_t attackerHeading; /* written by the hit test after the hit record */
    uint8_t _0A[6];
    int16_t timer;
    int16_t hitHeading;
    union {
        struct AppoAndDahCalbaniaRoutePoint *route;
        struct {
            uint8_t contact;
            uint8_t behavior;
            signed char routePoint;
            signed char nextRoutePoint;
        } frontOfBase;
    } routeData;
    union {
        struct {
            signed char previousRoutePoint;
            uint8_t moveEvents;
            uint8_t blinkTimer;
            signed char brightness;
            uint8_t effectRequest;
            uint8_t animationStartFrame;
            uint8_t checkCollision; /* when set, the update queues a collision check that frame */
            uint8_t _1F;
        } frontOfBase;
        struct {
            signed char pointCount;
            uint8_t moveEvents;
            uint8_t fallFlags;
            signed char routePoint;
            signed char nextRoutePoint;
            /* Frames after getting up during which hits are ignored and the model blinks. */
            signed char invincibilityTimer;
            uint8_t animationStartFrame;
            uint8_t _1F;
        } calbania;
    } frontOfBaseData;
} AppoAndDahData;

#define APPO_AND_DAH_DATA(e) ((AppoAndDahData *)&(e)->data)

#endif
