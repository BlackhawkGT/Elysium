#ifndef MML2_AREA_DOOR_H
#define MML2_AREA_DOOR_H

#include "scalar_types.h"

typedef struct AreaDoorSpot {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t heading;
} AreaDoorSpot;

typedef struct AreaDoor {
    signed char id;
    uint8_t param;
    uint8_t style;
    uint8_t _03;
    int16_t lockedMessage;
    uint8_t stage;
    uint8_t area;
    AreaDoorSpot trigger;
    AreaDoorSpot destination;
} AreaDoor;

#endif
