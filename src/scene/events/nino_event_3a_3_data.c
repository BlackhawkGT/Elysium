#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent3A_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent3A_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108434 in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent3ASteps[] = {
    NinoEvent3A_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent3A_ChangeAreaAndFinish,
};
