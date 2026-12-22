#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_stage3AEventSteps[];

/* 0x800F2840 */
void PlayStage3AEvent(EventScene *scene)
{
    g_stage3AEventSteps[scene->step](scene);
}
