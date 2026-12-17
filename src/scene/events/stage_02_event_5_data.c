#include "scene_event_steps.h"
#include "state_tables.h"

void Stage02Event_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void Stage02Event_ChangeStageOrReturnToTitle(EventScene *scene);

/* 0x800F23E4 */
EventSceneStepFunc g_stage02EventSteps[] = {
    Stage02Event_FixRandomSeedAndStart,
    RunEventTimelineWithActorCues,
    Stage02Event_ChangeStageOrReturnToTitle,
};
