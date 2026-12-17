#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent4E_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);
void CalincaEvent4E_RemoveEntityAndFinish(EventScene *scene);

/* 0x800F2614 */
EventSceneStepFunc g_calincaEvent4ESteps[] = {
    CalincaEvent4E_StartAndHoldPlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalincaEvent4E_RemoveEntityAndFinish,
};
