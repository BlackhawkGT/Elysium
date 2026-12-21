#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent71_StartTimeline(EventScene *scene);
void CalincaEvent71_RunTimelineFadingToWhite(EventScene *scene);
void CalincaEvent71_FadeOutAndRestartMainFlow(EventScene *scene);

/* 0x800FD318 in DAT/ST0E01T.BIN */
EventSceneStepFunc g_calincaEvent71Steps[] = {
    CalincaEvent71_StartTimeline,
    CalincaEvent71_RunTimelineFadingToWhite,
    CalincaEvent71_FadeOutAndRestartMainFlow,
};
