#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent1F_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void CalbaniaEvent1F_RemovePairAndFinish(EventScene *scene);

/* 0x80108A48 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1FSteps[] = {
    CalbaniaEvent1F_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1F_RemovePairAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_1f_2_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1FSteps, sizeof(g_calbaniaEvent1FSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1FSteps, sizeof(g_calbaniaEvent1FSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1FSteps, sizeof(g_calbaniaEvent1FSteps)},
    {0},
};
