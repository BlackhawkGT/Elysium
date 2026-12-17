#include "scene_event_steps.h"
#include "state_tables.h"

void MandaRuinsEvent0B_StartAndPlacePlayer(EventScene *scene);
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene);
void MandaRuinsEvent0B_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x80108770 */
EventSceneStepFunc g_mandaRuinsEvent0BSteps[] = {
    MandaRuinsEvent0B_StartAndPlacePlayer,
    MandaRuinsEvent09_RunSkippableTimeline,
    MandaRuinsEvent0B_RespawnEntitiesAndFinish,
};
