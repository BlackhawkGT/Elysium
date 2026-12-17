#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent21_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace_NoCueCheck(EventScene *scene);
void CalbaniaEvent21_ChangeStageAndFinish(EventScene *scene);

/* 0x80102DEC in DAT/ST3001T.BIN */
EventSceneStepFunc g_calbaniaEvent21Steps[] = {
    CalbaniaEvent21_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace_NoCueCheck,
    CalbaniaEvent21_ChangeStageAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_calbania_event_21_2_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_calbaniaEvent21Steps, sizeof(g_calbaniaEvent21Steps)},
    {"DAT/ST30T.BIN", (void *)&g_calbaniaEvent21Steps, sizeof(g_calbaniaEvent21Steps)},
    {0},
};
