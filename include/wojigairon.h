#ifndef MML2_WOJIGAIRON_H
#define MML2_WOJIGAIRON_H

#include "entity.h"
#include "scalar_types.h"
#include "hit_record.h"

typedef struct WojigaironData {
    union {
        struct {
            HitRecord headHit;
            uint32_t bodyHit;
            int16_t bodyHitX;
            int16_t bodyHitZ;
        } head;
        struct {
            uint8_t flags;
            uint8_t timer;
            uint8_t animationStartFrame;
            uint8_t _03[5];
            uint8_t variant2Flags;
            uint8_t _09[7];
        } small;
        struct {
            uint32_t hit;
            uint8_t _04[4];
            int16_t timer;
            uint8_t flags;
            uint8_t animationStartFrame;
            uint8_t enteredAlone;
            uint8_t savedPhase;
            uint8_t _0E[2];
        } windows;
        struct {
            uint8_t *effects[2];
            uint8_t holdAnimation;
            uint8_t unusedStartupByte;
            uint8_t animationStartFrame;
            uint8_t _0B[5];
        } partEffects;
    } headHitData;
    struct SmallEntity *companion;
    int16_t timer;
    int16_t headTurn;
    uint8_t _18;
    uint8_t status;
    uint8_t animationStartFrame;
    uint8_t waypoint;
    signed char debrisRounds;
    uint8_t shotTimer;
    uint8_t shotCount;
    signed char damageCooldown;
} WojigaironData;

#define WOJIGAIRON_DATA(e) ((WojigaironData *)&(e)->data)

extern void (*g_wojigaironWindowsSteps[])(Actor *self);

#endif
