#include "scene_event_steps.h"
#include "state_tables.h"

void MotherZoneEvent75_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void MotherZoneEvent75_RestoreRandomSeedAndFinish(EventScene *scene);

/* 0x80101BB4 */
EventSceneStepFunc g_motherZoneEvent75Steps[] = {
    MotherZoneEvent75_FixRandomSeedAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    MotherZoneEvent75_RestoreRandomSeedAndFinish,
};
