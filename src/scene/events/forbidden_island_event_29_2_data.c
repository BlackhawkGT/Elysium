#include "scene_event_steps.h"
#include "state_tables.h"

void ForbiddenIslandEvent29_FadeToWhiteAndStart(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void ForbiddenIslandEvent29_ReturnAndFinish(EventScene *scene);

/* 0x800FD1A0 in DAT/ST1D01T.BIN */
EventSceneStepFunc g_forbiddenIslandEvent29Steps[] = {
    ForbiddenIslandEvent29_FadeToWhiteAndStart,
    RunEventTimelineDimOnSkip_NoCueCheck,
    ForbiddenIslandEvent29_ReturnAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_forbidden_island_event_29_2_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_forbiddenIslandEvent29Steps, sizeof(g_forbiddenIslandEvent29Steps)},
    {"DAT/ST1DT.BIN", (void *)&g_forbiddenIslandEvent29Steps, sizeof(g_forbiddenIslandEvent29Steps)},
    {0},
};
