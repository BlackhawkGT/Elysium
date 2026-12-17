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

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_forbidden_island_event_2a_data[] = {
    {"DAT/ST1101T.BIN", (void *)&g_forbiddenIslandEvent2ASteps, sizeof(g_forbiddenIslandEvent2ASteps)},
    {"DAT/ST11T.BIN", (void *)&g_forbiddenIslandEvent2ASteps, sizeof(g_forbiddenIslandEvent2ASteps)},
    {0},
};
