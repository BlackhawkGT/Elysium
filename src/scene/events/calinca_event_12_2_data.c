#include "scene_event_steps.h"
#include "scene_functions.h"
#include "state_tables.h"

void CalincaEvent12_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);

/* 0x800ECE84 */
EventSceneStepFunc g_calincaEvent12Steps[] = {
    CalincaEvent12_StartAndPlacePlayer,
    RunEventTimelineAndAnimatePlayerFace,
    CalincaEvent12_RemoveEntityAndFinish,
};
