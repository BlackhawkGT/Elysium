#include "scene_event_steps.h"
#include "state_tables.h"

void Stage53Event60_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void Stage53Event60_ChangeStageAndFinish(EventScene *scene);

/* 0x800EF134 in DAT/ST5301T.BIN */
EventSceneStepFunc g_stage53Event60Steps[] = {
    Stage53Event60_StartAndPlayVoice,
    RunEventTimelineWithActorCues,
    Stage53Event60_ChangeStageAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_53_event_60_3_data[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event60Steps, sizeof(g_stage53Event60Steps)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event60Steps, sizeof(g_stage53Event60Steps)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event60Steps, sizeof(g_stage53Event60Steps)},
    {0},
};
