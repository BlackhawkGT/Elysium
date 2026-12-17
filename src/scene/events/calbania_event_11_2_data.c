#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void CalbaniaEvent11_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);

/* 0x800F2070 */
EventSceneStepFunc g_calbaniaEvent11Steps[] = {
    CalbaniaEvent11_StartAndPlacePlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalbaniaEvent11_GivePiggyAndFinish,
};
