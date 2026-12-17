#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaRuinsEvent4B_FadeOutAndStart(EventScene *scene);
void CalincaRuinsEvent4B_RunTimelineThenDim(EventScene *scene);
void CalincaRuinsEvent4B_ChangeAreaAndFinish(EventScene *scene);

/* 0x80104274 */
EventSceneStepFunc g_calincaRuinsEvent4BSteps[] = {
    CalincaRuinsEvent4B_FadeOutAndStart,
    CalincaRuinsEvent4B_RunTimelineThenDim,
    CalincaRuinsEvent4B_ChangeAreaAndFinish,
};
