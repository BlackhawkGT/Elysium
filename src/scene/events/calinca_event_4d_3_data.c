#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent4D_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);
void CalincaEvent4D_SpawnEntityAndFinish(EventScene *scene);

/* 0x800EFA74 */
EventSceneStepFunc g_calincaEvent4DSteps[] = {
    CalincaEvent4D_StartAndPlacePlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalincaEvent4D_SpawnEntityAndFinish,
};
