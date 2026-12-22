#include "scene_event_steps.h"
#include "state_tables.h"

void MandaRuinsEvent09_StartAndPlacePlayer(EventScene *scene);
void MandaRuinsEvent09_RunSkippableTimeline(EventScene *scene);
void MandaRuinsEvent09_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x801057BC */
EventSceneStepFunc g_mandaRuinsEvent09Steps[] = {
    MandaRuinsEvent09_StartAndPlacePlayer,
    MandaRuinsEvent09_RunSkippableTimeline,
    MandaRuinsEvent09_RespawnEntitiesAndFinish,
};
