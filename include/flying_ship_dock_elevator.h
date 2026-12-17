#ifndef MML2_FLYING_SHIP_DOCK_ELEVATOR_H
#define MML2_FLYING_SHIP_DOCK_ELEVATOR_H

#include "entity.h"

typedef struct ElevatorData {
    uint8_t _00[8];
    int16_t targetHeight;
    uint8_t moving;
    uint8_t timer;
    uint8_t childCount;
    uint8_t unusedMoveByte;
    uint8_t _0E[2];
} ElevatorData;

#define ELEVATOR_DATA(e) ((ElevatorData *)&(e)->data)

void FlyingShipDockElevator_WaitForSwitch(Model *self);

#endif
