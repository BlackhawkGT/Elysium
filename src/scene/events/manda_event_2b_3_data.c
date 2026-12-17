#include "scene_event_steps.h"
#include "state_tables.h"

void MandaEvent2B_SaveReturnSpotAndStart(EventScene *scene);
void RunSkippableEventTimeline(EventScene *scene);
void MandaEvent2B_ReturnPlayerAndFinish(EventScene *scene);

/* 0x800EFFFC */
EventSceneStepFunc g_mandaEvent2BSteps[] = {
    MandaEvent2B_SaveReturnSpotAndStart,
    RunSkippableEventTimeline,
    MandaEvent2B_ReturnPlayerAndFinish,
};
