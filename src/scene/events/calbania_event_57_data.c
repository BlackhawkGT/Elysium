#include "calbania_plains_stage.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent57_StartEntityDescent(EventScene *scene);
void CalbaniaEvent57_LowerEntityToLanding(EventScene *scene);
void CalbaniaEvent57_RemoveEntityAndFinish(EventScene *scene);

/* 0x800F1DBC */
EventSceneStepFunc g_calbaniaEvent57Steps[] = {
    CalbaniaEvent57_StartEntityDescent,
    CalbaniaEvent57_LowerEntityToLanding,
    CalbaniaEvent57_RemoveEntityAndFinish,
};

/* 0x800F1D80 */
SceneWord g_calbaniaEvent57CameraScript[11] = {
    SCENE_AT_FRAME(0), SCENE_CAMERA_PLACED, SCENE_FOCUS_ON_ENTITY(0, 256, 64, 256), SCENE_CAMERA_AT(2048, -1792, 7200),
    SCENE_END,
};
