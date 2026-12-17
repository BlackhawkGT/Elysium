#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void CalincaEvent4F_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);

/* 0x800F4D8C */
EventSceneStepFunc g_calincaEvent4FSteps[] = {
    CalincaEvent4F_StartAndPlacePlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalincaEvent4F_SwapEntitiesAndFinish,
};
