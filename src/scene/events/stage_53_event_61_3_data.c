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
