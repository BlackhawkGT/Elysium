#ifndef MML2_STAGE_EVENT_STATE_H
#define MML2_STAGE_EVENT_STATE_H

#include "scalar_types.h"

struct Actor;
struct EntityBody;
struct EntityHeader;
struct Model;
struct Unit;

typedef union StageEntityPointer {
    uint8_t *bytes;
    struct EntityHeader *header;
    struct Actor *actor;
    struct EntityBody *body;
    struct Model *model;
    struct Unit *unit;
} StageEntityPointer;

typedef struct StageEventState {
    uint8_t step;
    uint8_t subStep;
    uint8_t phase;
    uint8_t subPhase;
    StageEntityPointer entities[32];
} StageEventState;

/* One word store: sets the step and clears subStep, phase and subPhase. */
#define STAGE_EVENT_SET_STEP(state, value) (*(uint32_t *)&(state)->step = (value))
/* One halfword store: clears phase and subPhase. */

#endif
