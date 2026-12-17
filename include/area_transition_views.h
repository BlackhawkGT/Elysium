#ifndef MML2_AREA_TRANSITION_VIEWS_H
#define MML2_AREA_TRANSITION_VIEWS_H

#include "area_transition.h"

typedef union AreaTransitionWords {
    AreaTransition object;
    struct {
        uint8_t _00[0x10];
        uint32_t words[2];
    } position;
} AreaTransitionWords;

#define AREA_TRANSITION_DATA(transition) ((AreaTransitionWords *)(transition))

#endif
