#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent1E_StartAndPlayTwinVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void CalbaniaEvent1E_RemoveTwinAndFinish(EventScene *scene);

/* 0x80108858 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1ESteps[] = {
    CalbaniaEvent1E_StartAndPlayTwinVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1E_RemoveTwinAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_1e_2_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1ESteps, sizeof(g_calbaniaEvent1ESteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1ESteps, sizeof(g_calbaniaEvent1ESteps)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1ESteps, sizeof(g_calbaniaEvent1ESteps)},
    {0},
};
