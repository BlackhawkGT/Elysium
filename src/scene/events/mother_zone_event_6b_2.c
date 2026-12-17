#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_motherZoneEvent6BSteps[];

/* 0x800F7BC8 */
void PlayMotherZoneEvent6B(EventScene *scene)
{
    g_motherZoneEvent6BSteps[scene->step](scene);
}
