#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent20_StartAndPlayVoice(EventScene *scene);
void CalbaniaEvent20_RunTimelineAndRaisePlayer(EventScene *scene);
void CalbaniaEvent20_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108BCC in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent20Steps[] = {
    CalbaniaEvent20_StartAndPlayVoice,
    CalbaniaEvent20_RunTimelineAndRaisePlayer,
    CalbaniaEvent20_ChangeAreaAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_20_2_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent20Steps, sizeof(g_calbaniaEvent20Steps)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent20Steps, sizeof(g_calbaniaEvent20Steps)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent20Steps, sizeof(g_calbaniaEvent20Steps)},
    {0},
};
