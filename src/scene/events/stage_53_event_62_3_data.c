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
