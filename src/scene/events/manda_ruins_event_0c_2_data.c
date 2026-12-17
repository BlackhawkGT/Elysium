#include "scene_event_steps.h"
#include "state_tables.h"

void MandaRuinsEvent0C_SpawnBolaAndStart(EventScene *scene);
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene);
void MandaRuinsEvent0C_SwapModelsAndFinish(EventScene *scene);

/* 0x80108880 */
EventSceneStepFunc g_mandaRuinsEvent0CSteps[] = {
    MandaRuinsEvent0C_SpawnBolaAndStart,
    MandaRuinsEvent09_RunSkippableTimeline,
    MandaRuinsEvent0C_SwapModelsAndFinish,
};
