#include "scene_event_steps.h"
#include "state_tables.h"

void MandaRuinsEvent0A_StartAndSpawnBola(EventScene *scene);
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene);
void MandaRuinsEvent0A_SwapModelsAndFinish(EventScene *scene);

/* 0x8010589C */
EventSceneStepFunc g_mandaRuinsEvent0ASteps[] = {
    MandaRuinsEvent0A_StartAndSpawnBola,
    MandaRuinsEvent09_RunSkippableTimeline,
    MandaRuinsEvent0A_SwapModelsAndFinish,
};
