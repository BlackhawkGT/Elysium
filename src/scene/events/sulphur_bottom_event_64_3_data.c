#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomEvent64_StartFirstOrRepeatTimeline(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SulphurBottomEvent64_ChangeAreaOrOpenDoorAndFinish(EventScene *scene);

/* 0x800EDCC0 */
EventSceneStepFunc g_sulphurBottomEvent64Steps[] = {
    SulphurBottomEvent64_StartFirstOrRepeatTimeline,
    RunEventTimelineDimOnSkip,
    SulphurBottomEvent64_ChangeAreaOrOpenDoorAndFinish,
};
