#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent3B_LoadAreaAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent3B_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108850 in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent3BSteps[] = {
    NinoEvent3B_LoadAreaAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent3B_ChangeAreaAndFinish,
};
