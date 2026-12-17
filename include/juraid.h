#ifndef MML2_JURAID_H
#define MML2_JURAID_H

#include "scalar_types.h"
#include "state_tables.h"
#include "hit_record.h"

typedef struct JuraidData {
    HitRecord hit;
    HitRecord secondHit;
    uint32_t direction;
    int16_t hasChildUnits;
    int16_t timer;
    int16_t goalHeading;
    uint8_t turnsToDirection;
    uint8_t hitInterrupts;
    uint8_t attackSphere;
    uint8_t dropsOffLedges;
    uint8_t alerted;
    uint8_t spawnDust;
} JuraidData;
#define JURAID_DATA(e) ((JuraidData *)&(e)->data)

typedef union JuraidActorMotion {
    Actor actor;
    struct {
        uint8_t _00[offsetof(Actor, acceleration.x)];
        uint32_t accelerationXY;
        uint32_t accelerationZAndHeadTurn;
    } motion;
} JuraidActorMotion;

extern ActorFunc g_juraidPatrolPhases[];
extern ActorFunc g_juraidBreakApartPhases[];
extern ActorFunc g_juraidDefeatSteps[];
extern uint8_t g_juraidWallHeadings[16];
extern uint16_t g_juraidTurnDelays[8];
extern signed char g_juraidRunDurations[16];
extern uint8_t g_juraidLandingAnimations[20];

void Juraid_FallToGround(Actor *self);
uint32_t Juraid_MoveWithCollision(Actor *self);
void Juraid_SwingAround(Actor *self);
void Juraid_PivotToDirection(Actor *self);

#endif
