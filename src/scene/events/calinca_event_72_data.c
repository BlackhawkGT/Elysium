#include "calinca_event_setup.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalincaEvent72_WaitForCueTime60(EventScene *scene);
void CalincaEvent72_StandAndShowMessage(EventScene *scene);
void CalincaEvent72_TurnHead(EventScene *scene);
void CalincaEvent72_WaitForCueTime10(EventScene *scene);

/* 0x800F26B0 */
EventStep g_calincaEvent72Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalincaEvent72_WaitForCueTime60),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, CalincaEvent72_StandAndShowMessage),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, CalincaEvent72_TurnHead),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, CalincaEvent72_WaitForCueTime10),
    EVENT_END,
};

void CalincaEvent72_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndTurnPlayerHead(EventScene *scene);

/* 0x800F2720 */
EventSceneStepFunc g_calincaEvent72Steps[] = {
    CalincaEvent72_StartAndPlacePlayer,
    RunEventTimelineAndTurnPlayerHead,
    CalincaEvent72_FadeAndFinish,
};
