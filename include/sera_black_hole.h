#ifndef MML2_SERA_BLACK_HOLE_H
#define MML2_SERA_BLACK_HOLE_H

#include "entity.h"

typedef struct SeraBlackHoleWork {
    uint8_t spawnCount;
    uint8_t spawnInterval;
    signed char verticalSpeed;
    uint8_t ringHeight;
    ShortVector position;
    int16_t heading;
    int16_t ringOffset;
    uint8_t nextRing;
    uint8_t _0F;
    Unit *owner;
    uint8_t _14[8];
} SeraBlackHoleWork;

extern int16_t g_drawBufferTpages[2];
/* x/y pairs of the ring outline, scaled by the projected height. */
extern int16_t g_seraBlackHoleRing[22];

#define SERA_BLACK_HOLE_WORK(e) ((SeraBlackHoleWork *)&(e)->spawn)

#endif
