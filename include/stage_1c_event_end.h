#ifndef MML2_STAGE_1C_EVENT_END_H
#define MML2_STAGE_1C_EVENT_END_H
#include "area_transition_views.h"
#include "position_spot.h"
typedef union Stage1CArrival {
    PositionSpot spot;
    uint32_t words[2];
} Stage1CArrival;
extern PositionSpot g_stage1CArrival;
#endif
