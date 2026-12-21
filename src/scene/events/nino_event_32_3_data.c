#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent32_StartAndHidePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void NinoEvent32_ChangeAreaAndFinish(EventScene *scene);

/* 0x80101B78 in DAT/ST1902T.BIN */
EventSceneStepFunc g_ninoEvent32Steps[] = {
    NinoEvent32_StartAndHidePlayer,
    RunEventTimelineDimOnSkip,
    NinoEvent32_ChangeAreaAndFinish,
};
