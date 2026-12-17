#include "scene_event_steps.h"
#include "state_tables.h"

void SulphurBottomEvent66_StartAndHoldPlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SulphurBottomEvent66_ClearSecondKeyAndFinish(EventScene *scene);

/* 0x800EDF18 */
EventSceneStepFunc g_sulphurBottomEvent66Steps[] = {
    SulphurBottomEvent66_StartAndHoldPlayer,
    RunEventTimelineDimOnSkip,
    SulphurBottomEvent66_ClearSecondKeyAndFinish,
};
