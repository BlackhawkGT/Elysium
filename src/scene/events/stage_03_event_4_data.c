#include "scene_event_steps.h"
#include "state_tables.h"

void Stage03Event_StartTimeline(EventScene *scene);
void Stage03Event_RunSkippableTimeline(EventScene *scene);
void Stage03Event_FadeOutAndRestartMainFlow(EventScene *scene);

/* 0x800FEC20 */
EventSceneStepFunc g_stage03EventSteps[] = {
    Stage03Event_StartTimeline,
    Stage03Event_RunSkippableTimeline,
    Stage03Event_FadeOutAndRestartMainFlow,
};
