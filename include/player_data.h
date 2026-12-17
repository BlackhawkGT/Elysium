#ifndef MML2_PLAYER_DATA_H
#define MML2_PLAYER_DATA_H

#include "entity.h"
#include "scalar_types.h"

extern uint8_t g_playerTurnAnimations[4][4];

typedef struct FixedPosition {
    int x, y, z;
} FixedPosition;

typedef struct CapsulePoint {
    short x, y, z, pad;
} CapsulePoint;

typedef struct BladeArmBeamData {
    uint16_t count;
    uint16_t damageFlags;
    uint16_t size;
    uint16_t segments;
    uint16_t age; /* The beam fades out until this reaches 0. */
    uint16_t _0A;
    uint16_t enabled;
    uint16_t _0E;
    CapsulePoint end;
    EntityRotation angles;
    short _1E;
} BladeArmBeamData;

#endif
