#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent39_ChangeAreaAndStart(EventScene *scene);
void NinoEvent39_RunSkippableTimeline(EventScene *scene);
void NinoEvent39_ChangeAreaAndFinish(EventScene *scene);

/* 0x801080EC in DAT/ST1703T.BIN */
EventSceneStepFunc g_ninoEvent39Steps[] = {
    NinoEvent39_ChangeAreaAndStart,
    NinoEvent39_RunSkippableTimeline,
    NinoEvent39_ChangeAreaAndFinish,
};
