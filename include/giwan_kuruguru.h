#ifndef MML2_GIWAN_KURUGURU_H
#define MML2_GIWAN_KURUGURU_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct GiwanData {
    HitRecord hit;
    uint8_t _08[8];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    uint8_t animationFrame;
    uint8_t status;
    int16_t targetHeading;
    signed char lostSightTimer;
    signed char trackAngle;
    union {
        int16_t mode;
        struct {
            uint8_t modeLow;
            uint8_t swingPhase;
        } bytes;
    } modeData;
    signed char hitCooldown;
    uint8_t wallHits;
    uint32_t units;
} GiwanData;
#define GIWAN_DATA(e) ((GiwanData *)&(e)->data)

typedef struct KuruguruData {
    HitRecord hit;
    uint16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t moveHeading;
    union {
        uint16_t contact;
        uint8_t contactLow;
    } contactData;
    uint8_t flags;
    uint8_t hurt;
    uint8_t status;
    signed char armor;
    uint8_t _1A[2];
    union {
        int32_t floorHeight;
        int16_t floorHeightLow;
    } floorHeightData;
} KuruguruData;

#define KURUGURU_DATA(e) ((KuruguruData *)&(e)->data)

/* GiwanData.status bits; GIWAN_BLOCKED and GIWAN_NO_DAMAGE are next to the code that sets them. */
/* Set while it chases, attacks or calls its units; a hit then no longer turns it toward the player. */
#define GIWAN_ALERTED 0x02
/* The next chase starts with the longer lost-sight timer. */
#define GIWAN_RESET_LOST_SIGHT 0x04
#define GIWAN_STRIKING 0x08
#define GIWAN_HOLD_ANIMATION 0x10
/* The attack turns to the player at once instead of pausing first. */
#define GIWAN_SKIP_ATTACK_PAUSE 0x20
#define GIWAN_TURNING_TO_PLAYER 0x80

#endif
