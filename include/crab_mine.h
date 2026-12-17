#ifndef MML2_CRAB_MINE_H
#define MML2_CRAB_MINE_H

#include "entity.h"
#include "effect_functions.h"

typedef struct CrabMineData {
    union {
        HitRecord contact;
        int16_t bounceAngles[3];
    } motion;
    union {
        int16_t timer;
        uint8_t timerLow;
    } timerData;
    uint8_t swayFrame;
    uint8_t _0B;
    int16_t shadowSize;
    int16_t puffFrames;
} CrabMineData;

#define CRAB_MINE_DATA(e) ((CrabMineData *)&(e)->data)

extern CollisionShape g_crabMineCollisionShape;
extern ModelFunc g_crabMineStates[];
extern int16_t g_crabMineIdleSway[12];
extern int16_t g_crabMineMovingSway[12];

void CrabMine_Explode(Model *self);

#endif
