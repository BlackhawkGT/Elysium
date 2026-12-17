#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent71_StartTimeline(EventScene *scene);
void CalincaEvent71_RunTimelineFadingToWhite(EventScene *scene);
void CalincaEvent71_FadeOutAndRestartMainFlow(EventScene *scene);

/* 0x800FD318 in DAT/ST0E01T.BIN */
EventSceneStepFunc g_calincaEvent71Steps[] = {
    CalincaEvent71_StartTimeline,
    CalincaEvent71_RunTimelineFadingToWhite,
    CalincaEvent71_FadeOutAndRestartMainFlow,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calinca_event_71_2_data[] = {
    {"DAT/ST0E01T.BIN", (void *)&g_calincaEvent71Steps, sizeof(g_calincaEvent71Steps)},
    {"DAT/ST0E02T.BIN", (void *)&g_calincaEvent71Steps, sizeof(g_calincaEvent71Steps)},
    {"DAT/ST0ET.BIN", (void *)&g_calincaEvent71Steps, sizeof(g_calincaEvent71Steps)},
    {0},
};
