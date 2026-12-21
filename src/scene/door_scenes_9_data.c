#include "scene_event_steps.h"

void StartDoorScene0(EventScene *scene);
void RunEventSceneTimeline(EventScene *scene);
void FinishDoorScene0(EventScene *scene);

/* 0x800EFBEC in DAT/ST1AT.BIN (US 0x800EFEF8) */
EventSceneStepFunc g_doorScene0Steps[3] = {
    StartDoorScene0,
    RunEventSceneTimeline,
    FinishDoorScene0,
};
