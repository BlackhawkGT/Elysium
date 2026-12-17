#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomEvent65_StartTimeline(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SulphurBottomEvent65_ChangeAreaAndFinish(EventScene *scene);

/* 0x800EDDEC */
EventSceneStepFunc g_sulphurBottomEvent65Steps[] = {
    SulphurBottomEvent65_StartTimeline,
    RunEventTimelineDimOnSkip,
    SulphurBottomEvent65_ChangeAreaAndFinish,
};
