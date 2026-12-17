#include "scene_event_steps.h"
#include "state_tables.h"

void ElysiumEvent_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void ElysiumEvent_RemoveEntityAndFinish(EventScene *scene);

/* 0x800FE7E8 */
EventSceneStepFunc g_elysiumEventSteps[] = {
    ElysiumEvent_StartAndHoldPlayer,
    RunEventTimelineDimOnSkip,
    ElysiumEvent_RemoveEntityAndFinish,
};
