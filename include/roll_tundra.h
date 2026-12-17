#ifndef MML2_ROLL_TUNDRA_H
#define MML2_ROLL_TUNDRA_H

#include "callbacks_entity.h"
#include "roll.h"

#define ROLL_HOLD_FRAME 0x20
#define ROLL_CONTACT_WALL_X 0x01
#define ROLL_CONTACT_WALL_Z 0x02

extern ActorFunc g_rollCalincaTundraStates[];
extern ActorFunc g_rollCalincaTundraFollowSteps[];

typedef struct RollCollisionResult {
    uint16_t collision;
    uint16_t wallAngle;
} RollCollisionResult;

#endif
