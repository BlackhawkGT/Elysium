#ifndef MML2_NAKEL_H
#define MML2_NAKEL_H

#include "collision_shape.h"
#include "entity.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "hit_record.h"

typedef struct NakelData {
    struct NakelHitData *hits;
    int16_t homeX;
    int16_t homeZ;
    int16_t homeHeading;
    int16_t damageTaken;
    int16_t groundY;
    uint8_t status;
    uint8_t timer;
    uint8_t countdown;
    signed char direction;
    signed char previousDirection;
    uint8_t moveCount;
    uint8_t areaSignal;
    uint8_t signalBits;
    uint8_t _16[0xa];
} NakelData;

#define NAKEL_DATA(e) ((NakelData *)&(e)->data)

typedef struct NakelHitData {
    HitRecord hits[2];
    struct {
        ShortVector position;
        int16_t unused;
    } splashPoints[2];
} NakelHitData;

extern CollisionShape g_nakelCollisionShape;
extern ActorFunc g_nakelFightSteps[];
extern uint16_t g_nakelRiseToSurfaceFrameMoveY[26];
extern uint16_t g_nakelRiseToSurfaceFrameMoveZ[26];
extern uint16_t g_nakelLeapAcrossFrameMoveY[50];
extern uint16_t g_nakelLeapAcrossFrameMoveZ[50];
extern int16_t g_nakelPoseRise[30];
extern int16_t g_nakelPoseAdvance[30];

#endif
