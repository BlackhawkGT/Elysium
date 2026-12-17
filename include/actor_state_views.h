#ifndef MML2_ACTOR_STATE_VIEWS_H
#define MML2_ACTOR_STATE_VIEWS_H

#include "entity.h"

typedef union ActorStateWords {
    Actor object;
    struct {
        uint8_t _00[8];
        uint16_t stateAndStep;
        uint16_t phaseAndSubPhase;
    } state;
} ActorStateWords;

#define ACTOR_STATE_DATA(actor) ((ActorStateWords *)(actor))

#endif
