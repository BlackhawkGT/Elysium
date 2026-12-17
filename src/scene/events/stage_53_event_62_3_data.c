#include "scene_event_steps.h"
#include "state_tables.h"

void Stage53Event62_StartAndSpawnSmoke(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void Stage53Event62_ChangeStageAndFinish(EventScene *scene);

/* 0x800EF3F4 in DAT/ST5301T.BIN */
EventSceneStepFunc g_stage53Event62Steps[] = {
    Stage53Event62_StartAndSpawnSmoke,
    RunEventTimelineWithActorCues,
    Stage53Event62_ChangeStageAndFinish,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_53_event_62_3_data[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62Steps, sizeof(g_stage53Event62Steps)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62Steps, sizeof(g_stage53Event62Steps)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62Steps, sizeof(g_stage53Event62Steps)},
    {0},
};
