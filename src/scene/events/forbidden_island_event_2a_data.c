#include "scene_event_steps.h"

void ForbiddenIslandEvent2A_StartAndPlacePlayer(EventScene *scene);
void ForbiddenIslandEvent2A_RunSkippableTimeline(EventScene *scene);
void ForbiddenIslandEvent2A_RespawnEntitiesAndFinish(EventScene *scene);

/* 0x800F3164 in DAT/ST11T.BIN */
EventSceneStepFunc g_forbiddenIslandEvent2ASteps[3] = {
    ForbiddenIslandEvent2A_StartAndPlacePlayer,
    ForbiddenIslandEvent2A_RunSkippableTimeline,
    ForbiddenIslandEvent2A_RespawnEntitiesAndFinish,
};
