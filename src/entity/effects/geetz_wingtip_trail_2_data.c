#include "geetz_wingtip_trail_states.h"
#include "state_tables.h"

/* 0x800F9898 */
GeetzWingtipTrailFunc g_geetzWingtipTrailStates[] = {
    GeetzWingtipTrail_Init,
    GeetzWingtipTrail_TrackAndDraw,
};
