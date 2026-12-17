#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_elysiumEventSteps[];

/* 0x800F6B10 */
void PlayElysiumEvent(EventScene *scene)
{
    g_elysiumEventSteps[scene->step](scene);
}
