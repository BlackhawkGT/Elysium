#include "scene_event_steps.h"
#include "scene_script.h"
#include "state_tables.h"

/* 0x8010610C */
SceneWord g_ninoEvent33CameraScript[3] = {
    SCENE_AT_FRAME(0),
    SCENE_AT_CUE(1, 0),
    SCENE_END,
};

void NinoEvent33_FindZimmermanAndStart(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent33_HurtPlayerAndFinish(EventScene *scene);

/* 0x80106128 */
EventSceneStepFunc g_ninoEvent33Steps[] = {
    NinoEvent33_FindZimmermanAndStart,
    RunEventTimelineDimOnSkip,
    NinoEvent33_HurtPlayerAndFinish,
};
