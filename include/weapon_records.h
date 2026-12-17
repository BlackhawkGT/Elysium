#ifndef MML2_WEAPON_RECORDS_H
#define MML2_WEAPON_RECORDS_H

#include "scalar_types.h"

typedef struct WeaponRecord {
    uint8_t fireFrame;
    uint8_t rapidFireBaseFrame;
    uint8_t endFireFrame;
    uint8_t canRepeat;
    uint8_t firesWhileMoving;
    uint8_t keepsFiringOnLanding;
    uint8_t canTurnWhileFiring;
    uint8_t effectType;
} WeaponRecord;

#endif
