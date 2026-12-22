#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent3E_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent3E_ChangeStageAndFinish(EventScene *scene);

/* 0x801083FC in DAT/ST1703T.BIN */
EventSceneStepFunc g_ninoEvent3ESteps[] = {
    NinoEvent3E_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    NinoEvent3E_ChangeStageAndFinish,
};
