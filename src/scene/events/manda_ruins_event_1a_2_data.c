#include "scene_event_steps.h"
#include "state_tables.h"

void MandaRuinsEvent1A_StartAndPlacePlayer(EventScene *scene);
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene);
void MandaRuinsEvent1A_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x8010736C */
EventSceneStepFunc g_mandaRuinsEvent1ASteps[] = {
    MandaRuinsEvent1A_StartAndPlacePlayer,
    MandaRuinsEvent09_RunSkippableTimeline,
    MandaRuinsEvent1A_RespawnEntitiesAndFinish,
};
