#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaRuinsEvent49_StartAndSpawnHangekals(EventScene *scene);
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene);
void CalincaRuinsEvent49_FinishAndChangeArea(EventScene *scene);

/* 0x80104120 */
EventSceneStepFunc g_calincaRuinsEvent49Steps[] = {
    CalincaRuinsEvent49_StartAndSpawnHangekals,
    RunEventTimelineDimOnSkip_NoCueCheck,
    CalincaRuinsEvent49_FinishAndChangeArea,
};
