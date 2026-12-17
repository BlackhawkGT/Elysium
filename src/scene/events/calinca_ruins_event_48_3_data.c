#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaRuinsEvent48_HidePlayerAndSetTransition(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void CalincaRuinsEvent48_ChangeAreaAndFinish(EventScene *scene);

/* 0x800FF18C */
EventSceneStepFunc g_calincaRuinsEvent48Steps[] = {
    CalincaRuinsEvent48_HidePlayerAndSetTransition,
    RunEventTimelineDimOnSkip_NoCueCheck,
    CalincaRuinsEvent48_ChangeAreaAndFinish,
};
