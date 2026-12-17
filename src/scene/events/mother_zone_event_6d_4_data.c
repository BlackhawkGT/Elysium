#include "scene_event_steps.h"
#include "state_tables.h"

void MotherZoneEvent6D_LoadVoiceAndStart(EventScene *scene);
void MotherZoneEvent6D_RunTimelineSkipToWhite(EventScene *scene);
void MotherZoneEvent6D_ChangeToStaffRollAndFinish(EventScene *scene);

/* 0x80101A58 */
EventSceneStepFunc g_motherZoneEvent6DSteps[] = {
    MotherZoneEvent6D_LoadVoiceAndStart,
    MotherZoneEvent6D_RunTimelineSkipToWhite,
    MotherZoneEvent6D_ChangeToStaffRollAndFinish,
};
