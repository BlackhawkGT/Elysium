#include "calinca_event_setup.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent72_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);

/* 0x800F2720 */
EventSceneStepFunc g_calincaEvent72Steps[] = {
    CalincaEvent72_StartAndPlacePlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalincaEvent72_FadeAndFinish,
};
