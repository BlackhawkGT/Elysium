#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomEvent67_StartTimeline(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SulphurBottomEvent67_ChangeAreaAndFinish(EventScene *scene);

/* 0x800EE044 */
EventSceneStepFunc g_sulphurBottomEvent67Steps[] = {
    SulphurBottomEvent67_StartTimeline,
    RunEventTimelineDimOnSkip,
    SulphurBottomEvent67_ChangeAreaAndFinish,
};
