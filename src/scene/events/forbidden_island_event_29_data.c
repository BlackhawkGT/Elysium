#include "scene_data.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800E72E0 */
TransitionSpot g_forbiddenIslandEvent29ReturnSpot = { { 1755, -594, 4702, 1894 } };

void ForbiddenIslandEvent29_FadeToWhiteAndStart(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void ForbiddenIslandEvent29_ReturnAndFinish(EventScene *scene);

/* 0x800FD1A0 in DAT/ST1D01T.BIN */
EventSceneStepFunc g_forbiddenIslandEvent29Steps[] = {
    ForbiddenIslandEvent29_FadeToWhiteAndStart,
    RunEventTimelineDimOnSkip_NoCueCheck,
    ForbiddenIslandEvent29_ReturnAndFinish,
};
