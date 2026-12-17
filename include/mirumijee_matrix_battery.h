#ifndef MML2_MIRUMIJEE_MATRIX_BATTERY_H
#define MML2_MIRUMIJEE_MATRIX_BATTERY_H

#include "scalar_types.h"
#include "struct_copies.h"
#include "hit_record.h"

typedef struct MirumijeeData {
    HitRecord hit;
    uint16_t hitHeading;
    uint8_t _0A[6];
    union {
        int16_t timer;
        uint8_t timerLow;
    } extra;
    int16_t turnSpeed;
    uint8_t _14;
    uint8_t contact;
    uint8_t status;
    signed char hitsLeft;
    union {
        uint16_t turnDirection;
        uint8_t turnDirectionLow;
    } turnDirectionData;
    uint8_t _1A[2];
    signed char stateTimer;
    uint8_t _1D;
    int16_t fallHeading;
} MirumijeeData;
#define MIRUMIJEE_DATA(e) ((MirumijeeData *)&(e)->data)

typedef struct MatrixBatteryData {
    HitRecord hit;
    int16_t barrelPitch;
    int16_t turretTurn;
    int16_t goalPitch;
    int16_t goalHeading;
    signed char turnState;
    signed char pitchState;
    int16_t timer;
    uint8_t fired;
    uint8_t turnSoundTimer;
    uint8_t pitchSoundTimer;
    uint8_t hitCooldown;
    uint8_t broken;
    uint8_t hurt;
    uint8_t _1A[6];
} MatrixBatteryData;

#define MATRIX_BATTERY_DATA(e) ((MatrixBatteryData *)&(e)->data)

typedef LongVector PaddedWorldPoint;
typedef PaddedShortVector PaddedPoint;

#endif
