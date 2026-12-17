#ifndef MML2_GLYDE_DRACHE_DEFENSE_CRUISE_H
#define MML2_GLYDE_DRACHE_DEFENSE_CRUISE_H
#include "scalar_types.h"
typedef struct GlydeDracheTurnLimit {
    uint8_t limit;
    uint8_t _01;
} GlydeDracheTurnLimit;
extern uint8_t g_glydeDracheCruiseTimes[16];
extern GlydeDracheTurnLimit g_glydeDracheTurnLimits[8];
extern uint8_t g_glydeDracheStraightTimes[16];
#endif
