#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

/* 0x801018D4 */
SceneWord g_abandonedMineEvent53Commands[11] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_FOLLOWS_ENTITY,
    SCENE_FOCUS_ON_ENTITY(0, 0, -160, 0),
    SCENE_CAMERA_ANGLE(600, 4524, 1548),
    SCENE_END,
};

void AbandonedMineEvent53_StartAndLoadSceneData(EventScene *scene);
void RunEventTimelineNoFadeOnSkip(EventScene *scene);
void AbandonedMineEvent53_SwapModelsAndFinish(EventScene *scene);

/* 0x80101918 */
EventSceneStepFunc g_abandonedMineEvent53Steps[] = {
    AbandonedMineEvent53_StartAndLoadSceneData,
    RunEventTimelineNoFadeOnSkip,
    AbandonedMineEvent53_SwapModelsAndFinish,
};
