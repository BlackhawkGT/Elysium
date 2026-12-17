#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent35_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent35_ChangeAreaAndFinish(EventScene *scene);

/* 0x80105600 */
EventSceneStepFunc g_ninoEvent35Steps[] = {
    NinoEvent35_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent35_ChangeAreaAndFinish,
};
