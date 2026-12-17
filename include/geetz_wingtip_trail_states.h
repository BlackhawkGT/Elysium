#ifndef MML2_GEETZ_WINGTIP_TRAIL_STATES_H
#define MML2_GEETZ_WINGTIP_TRAIL_STATES_H

#include "entity.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"

typedef struct GeetzWingtipTrailPacket {
    DR_MODE mode;
    POLY_G4 polygons[4];
} GeetzWingtipTrailPacket;

extern GeetzWingtipTrailFunc g_geetzWingtipTrailStates[2];

void GeetzWingtipTrail_Init(Model *self, GeetzWingtipTrailWork *trail);
void GeetzWingtipTrail_TrackAndDraw(Model *self, GeetzWingtipTrailWork *trail);

#endif
