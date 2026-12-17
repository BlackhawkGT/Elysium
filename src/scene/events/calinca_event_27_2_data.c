#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent27_StartDoorScene(EventScene *scene);
void CalincaEvent27_RunTimelineAndTurnPair(EventScene *scene);
void CalincaEvent27_ChangeAreaAndFinish(EventScene *scene);

/* 0x800EF2C4 */
EventSceneStepFunc g_calincaEvent27Steps[] = {
    CalincaEvent27_StartDoorScene,
    CalincaEvent27_RunTimelineAndTurnPair,
    CalincaEvent27_ChangeAreaAndFinish,
};
