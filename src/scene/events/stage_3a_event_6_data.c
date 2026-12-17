#include "scene_event_steps.h"
#include "state_tables.h"

void Stage3AEvent_FixRandomSeedAndStart(EventScene *scene);
void Stage3AEvent_RunSkippableTimeline(EventScene *scene);
void Stage3AEvent_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x800F678C */
EventSceneStepFunc g_stage3AEventSteps[] = {
    Stage3AEvent_FixRandomSeedAndStart,
    Stage3AEvent_RunSkippableTimeline,
    Stage3AEvent_RestoreRandomSeedAndFinish,
};
