#ifndef MML2_LEOPORDO_MOVE_PATTERN_H
#define MML2_LEOPORDO_MOVE_PATTERN_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct LeopordoMovePatternData {
    HitRecord hit;
    int16_t groundPitch;
    int16_t groundRoll;
    int16_t targetHeading;
    uint8_t moveMode;
    uint8_t moveFlags;
    int16_t turnSide;
    signed char turretTurnSpeed;
    signed char turretTurnStep;
    signed char sightDelay;
    signed char turnSpeed;
    uint8_t turretMode;
    uint8_t moveEvents;
    uint8_t actionFlags;
    signed char behavior;
    signed char shotsLeft;
    signed char turnDelay;
    int16_t timedMove;
    signed char shootingState;
    signed char moveSoundTimer;
} LeopordoMovePatternData;

extern uint8_t g_leopordoMoveTimings[16];

#endif
