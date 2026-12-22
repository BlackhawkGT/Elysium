#ifndef MML2_TANKS_H
#define MML2_TANKS_H

#include "scalar_types.h"
#include "hit_record.h"

typedef struct BonneTankData {
    union {
        uint32_t hit;
        struct {
            int16_t cueTime;
            uint8_t sceneCueByte;
            uint8_t unusedCueByte;
        } cue;
    } hitData;
    uint16_t hitX;
    uint16_t hitZ;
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
    uint8_t shotsLeft;
    signed char turnDelay;
    uint8_t homeCellX;
    uint8_t homeCellZ;
    uint8_t shootingState;
    signed char moveSoundTimer;
} BonneTankData;
#define BONNE_TANK_DATA(e) ((BonneTankData *)&(e)->data)

typedef struct GlydeTankData {
    HitRecord hit;
    int16_t groundPitch;
    int16_t groundRoll;
    int16_t targetHeading;
    uint8_t moveMode;
    uint8_t moveFlags;
    int16_t turnSide;
    uint8_t _12[2];
    uint8_t fireTimer;
    uint8_t deathTimer;
    uint8_t moveEvents;
    uint8_t actionFlags;
    uint8_t fireRequest;
    uint8_t waitTimer;
    signed char homeCellX;
    signed char homeCellZ;
    signed char attackStage;
    signed char moveSoundTimer;
    uint8_t _1E[2];
} GlydeTankData;

#define GLYDE_TANK_DATA(e) ((GlydeTankData *)&(e)->data)

typedef struct FloorSpot {
    int16_t x, y, z;
    int16_t needsFloorHeight;
} FloorSpot;

struct Actor;

int TurnTurretAndCheckAligned(struct Actor *self);
FloorSpot Leopordo_GetCellFloorPosition(struct Actor *self, short *spot, int searchFloor);

#endif
