#ifndef MML2_RISING_SMOKE_WORK_VIEWS_H
#define MML2_RISING_SMOKE_WORK_VIEWS_H

#include "entity.h"
#include "models_misc.h"

/* The model from its spawn settings (+0x0C) through the smoke puffs. */
typedef struct RisingSmokeTrail {
    signed char driftX;
    signed char driftZ;
    uint16_t duration;
    EntityPositionData position;
    EntityPosition previousPosition;
    RisingSmokeWork work;
} RisingSmokeTrail;

#define RISING_SMOKE_TRAIL(model) ((RisingSmokeTrail *)&(model)->spawn)

#endif
