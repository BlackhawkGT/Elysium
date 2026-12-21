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
