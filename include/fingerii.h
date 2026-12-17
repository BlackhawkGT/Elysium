#ifndef MML2_FINGERII_H
#define MML2_FINGERII_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct FingeriiRisingData {
    HitRecord hit;
    union {
        uint16_t status;
        uint8_t statusLow;
        struct {
            uint8_t low;
            uint8_t high;
        } bytes;
    } statusData;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    uint32_t mapCollision;
    uint16_t nearbyLink;
    int16_t targetHeading;
    int16_t turnTime;
    uint16_t homeHeading;
    uint8_t chargeEffect;
    uint8_t ball;
    signed char ballHoldTime;
    uint8_t watching;
    int16_t riseHeight;
    uint8_t _1E[2];
} FingeriiRisingData;

#define FINGERII_GLOW 0x0010
#define FINGERII_RELEASE 0x0080
#define FINGERII_THROW 0x0040

typedef struct FingeriiData {
    HitRecord hit;
    union {
        uint16_t status;
        uint8_t statusLow;
    } statusData;
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    uint32_t mapCollision;
    union {
        uint16_t flankLink;
        uint8_t flankLinkLow;
    } flankLinkData;
    int16_t groundY;
    uint8_t chargeEffect;
    uint8_t ball;
    signed char ballHoldTime;
    uint8_t action;
    int16_t targetHeading;
    int16_t turnTime;
    uint8_t _1C[4];
} FingeriiData;

#define FINGERII_STILL 0x0001

#define FINGERII_DATA(e) ((FingeriiData *)&(e)->data)
#define FINGERII_INVULNERABLE 0x2
#define FINGERII_GLOW_OFF 0x0020
/* Fully risen from the floor. Steps read it as the top bit of statusData.bytes.high to choose where to go back to. */
#define FINGERII_RISEN 0x8000

#endif
