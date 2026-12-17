#ifndef MML2_HANGEKAL_H
#define MML2_HANGEKAL_H

#include "scalar_types.h"
#include "hit_record.h"
#define FLAG_HANGEKAL_CAUGHT_FIRST 0x3f1
#define FLAG_HANGEKAL_CAUGHT_SECOND 0x3f2
#define FLAG_HANGEKAL_CAUGHT_THIRD 0x3f3

typedef struct HangekalData {
    HitRecord hit;
    uint16_t hitHeading;
    uint8_t _0A[6];
    int16_t timer;
    int16_t targetHeading;
    uint8_t status;
    signed char randomTurn;
    uint8_t animationStartFrame;
    uint8_t recentHits;
    int16_t totalHits;
    int16_t hitCooldown;
    int16_t spawnX;
    int16_t spawnZ;
} HangekalData;

#define HANGEKAL_CARRIED 0x01

#define HANGEKAL_THROWN 0x04 /* thrown by the player, so its hit sphere hurts what it hits */

#define HANGEKAL_STARTLED 0x10

#define HANGEKAL_HIT_HEAVY 0x20

#define HANGEKAL_LONG_HIT_COOLDOWN 0x40

#define HANGEKAL_UNSEEN 0x08

#define HANGEKAL_BOUNCES_OFF_WALLS 0x02

#endif
