#include "scene_event_steps.h"
#include "state_tables.h"

void Stage49Event_SaveReturnSpotAndStart(EventScene *scene);
void Stage49Event_RunSkippableTimelineAndFace(EventScene *scene);
void Stage49Event_ReturnPlayerAndFinish(EventScene *scene);

/* 0x800EC97C */
EventSceneStepFunc g_stage49EventSteps[] = {
    Stage49Event_SaveReturnSpotAndStart,
    Stage49Event_RunSkippableTimelineAndFace,
    Stage49Event_ReturnPlayerAndFinish,
};
