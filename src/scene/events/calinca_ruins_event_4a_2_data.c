#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaRuinsEvent4A_StartAndFadeMusic(EventScene *scene);
void RunEventTimelineDimOnSkip_EndAtPhase1(EventScene *scene);
void CalincaRuinsEvent4A_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x801041EC */
EventSceneStepFunc g_calincaRuinsEvent4ASteps[] = {
    CalincaRuinsEvent4A_StartAndFadeMusic,
    RunEventTimelineDimOnSkip_EndAtPhase1,
    CalincaRuinsEvent4A_RespawnEntitiesAndFinish,
};
