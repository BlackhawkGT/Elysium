#include "scene_event_steps.h"
#include "state_tables.h"

void AbandonedMineEvent53_StartAndLoadSceneData(EventScene *scene);
void RunEventTimelineNoFadeOnSkip(EventScene *scene);
void AbandonedMineEvent53_SwapModelsAndFinish(EventScene *scene);

/* 0x80101918 */
EventSceneStepFunc g_abandonedMineEvent53Steps[] = {
    AbandonedMineEvent53_StartAndLoadSceneData,
    RunEventTimelineNoFadeOnSkip,
    AbandonedMineEvent53_SwapModelsAndFinish,
};
