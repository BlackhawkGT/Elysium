#include "scene_event_steps.h"
#include "state_tables.h"

void Stage53Event61_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void Stage53Event61_ChangeStageAndFinish(EventScene *scene);

/* 0x800EF2B0 in DAT/ST5301T.BIN */
EventSceneStepFunc g_stage53Event61Steps[] = {
    Stage53Event61_StartAndPlayVoice,
    RunEventTimelineWithActorCues,
    Stage53Event61_ChangeStageAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_53_event_61_3_data[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event61Steps, sizeof(g_stage53Event61Steps)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event61Steps, sizeof(g_stage53Event61Steps)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event61Steps, sizeof(g_stage53Event61Steps)},
    {0},
};
