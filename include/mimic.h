#ifndef MML2_MIMIC_H
#define MML2_MIMIC_H

#include "scalar_types.h"
#include "hit_record.h"

struct Actor;
extern void (*g_mimicStates[])(struct Actor *self);
extern void (*g_abandonedMineMimicStates[])(struct Actor *self);
uint32_t Mimic_MoveWithCollision(struct Actor *self);

#define MIMIC_NO_HIT_SPHERES 0x1
/* Adds a second body sphere higher up. */
#define MIMIC_UPPER_HIT_SPHERE 0x10
#define MIMIC_NO_LOCK_ON 0x80

typedef struct MimicData {
    HitRecord hit;
    uint16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t moveHeading;
    uint8_t walkMode;
    uint8_t startWalk;
    signed char status;
    signed char walkTimer;
    uint8_t contact;
    signed char hitsLeft;
    uint8_t playsAnimation;
    uint8_t areaSignal;
    int16_t aimX;
    int16_t aimZ;
} MimicData;
#define MIMIC_DATA(e) ((MimicData *)&(e)->data)

typedef struct TreasureChestData {
    uint8_t animationFrame;
    uint8_t _01[0x1f];
} TreasureChestData;

#define TREASURE_CHEST_DATA(e) ((TreasureChestData *)&(e)->data)

#endif
