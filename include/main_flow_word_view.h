#ifndef MML2_MAIN_FLOW_WORD_VIEW_H
#define MML2_MAIN_FLOW_WORD_VIEW_H

#include "main_flow.h"

typedef union MainFlowWords {
    MainFlowState object;
    struct {
        uint16_t stateAndPhase;
        uint16_t reset;
    } words;
} MainFlowWords;
#define MAIN_FLOW_WORD_DATA(state) ((MainFlowWords *)(state))

#endif
