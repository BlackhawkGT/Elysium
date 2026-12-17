#include "scene_event_steps.h"
#include "state_tables.h"

void Stage52Event_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void Stage52Event_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x800FA220 */
EventSceneStepFunc g_stage52EventSteps[] = {
    Stage52Event_FixRandomSeedAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    Stage52Event_RestoreRandomSeedAndFinish,
};
