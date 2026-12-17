#include "game_functions.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent1D_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x80108750 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent1DSteps[] = {
    CalbaniaEvent1D_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    CalbaniaEvent1D_RemoveTwinsAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_1d_2_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_calbaniaEvent1DSteps, sizeof(g_calbaniaEvent1DSteps)},
    {"DAT/ST1F02T.BIN", (void *)&g_calbaniaEvent1DSteps, sizeof(g_calbaniaEvent1DSteps)},
    {"DAT/ST1FT.BIN", (void *)&g_calbaniaEvent1DSteps, sizeof(g_calbaniaEvent1DSteps)},
    {0},
};
