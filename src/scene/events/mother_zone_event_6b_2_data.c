#include "scene_event_steps.h"
#include "state_tables.h"

void MotherZoneEvent6B_LoadVoiceAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void MotherZoneEvent6B_SpawnSeraAndFinish(EventScene *scene);

/* 0x800FBB14 */
EventSceneStepFunc g_motherZoneEvent6BSteps[] = {
    MotherZoneEvent6B_LoadVoiceAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    MotherZoneEvent6B_SpawnSeraAndFinish,
};
