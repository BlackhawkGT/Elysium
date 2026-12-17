#ifndef MML2_SMOKE_RIBBON_TRAIL_H
#define MML2_SMOKE_RIBBON_TRAIL_H

#include "entity.h"
#include "geetz_wingtip_trail_work.h"

typedef union SmokeRibbonTrailModel {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, rotation.pitch)];
        GeetzWingtipTrailWork work;
    } trail;
} SmokeRibbonTrailModel;

#define SMOKE_RIBBON_TRAIL_DATA(model) ((SmokeRibbonTrailModel *)(model))

extern GeetzWingtipTrailFunc g_smokeRibbonTrailStates[2];

void InitTrailFromOwner(Model *self, GeetzWingtipTrailWork *trail);
void DrawOwnerTrail(Model *self, GeetzWingtipTrailWork *trail);

#endif
