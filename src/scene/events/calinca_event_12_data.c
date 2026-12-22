#include "event_timeline.h"
#include "game_functions.h"
#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void CalincaEvent12_Part0Cue0(EventScene *scene);

/* 0x800ECE2C */
EventStep g_calincaEvent12Timeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, CalincaEvent12_Part0Cue0),
    EVENT_END,
};

void CalincaEvent12_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x800ECE84 */
EventSceneStepFunc g_calincaEvent12Steps[] = {
    CalincaEvent12_StartAndPlacePlayer,
    RunEventTimelineAndAnimatePlayerFace,
    CalincaEvent12_RemoveEntityAndFinish,
};
