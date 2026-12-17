#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent34_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent34_ChangeStageAndFinish(EventScene *scene);

/* 0x80106324 */
EventSceneStepFunc g_ninoEvent34Steps[] = {
    NinoEvent34_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent34_ChangeStageAndFinish,
};
