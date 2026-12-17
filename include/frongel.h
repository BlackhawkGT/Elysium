#ifndef MML2_FRONGEL_H
#define MML2_FRONGEL_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct FrongelData {
    HitRecord hit;
    int16_t timer;
    int16_t bounceHeading;
    uint8_t moveEvents;
    signed char swingBits;
    int16_t swingOffset;
    int16_t waitTimer;
    int16_t swingHeight;
    uint8_t contact;
    uint8_t behaviorFlags;
    int16_t hurtTimer;
    union {
        struct {
            uint8_t damageWorkByte;
            uint8_t areaSignal;
            uint8_t signalBits;
            uint8_t mode;
        } signals;
        struct {
            int16_t swingFrom;
            int16_t swingTo;
        } swing;
    } movement;
    union {
        signed char waiting;
        signed char swingReversed;
    } waitingData;
    signed char countdown;
    uint8_t glow;
    uint8_t rollLeft;
} FrongelData;
#define FRONGEL_DATA(e) ((FrongelData *)&(e)->data)

/* Bits of behaviorFlags in the Manda Ruins Frongel and of swingBits in the other one. */
#define FRONGEL_NO_HIT_SPHERE 0x01
#define FRONGEL_IGNORES_HITS 0x02
#define FRONGEL_NO_FALL 0x08
/* Set when thrown; its sphere then hurts other enemies. */
#define FRONGEL_HURTS_ON_TOUCH 0x10
#define FRONGEL_ATTACKING 0x20
/* It turns away from walls and does not land. */
#define FRONGEL_BOUNCES 0x40
#define FRONGEL_NO_LOCK_ON 0x80

#endif
