#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_motherZoneEvent6DSteps[];

/* 0x800F72C8 */
void PlayMotherZoneEvent6D(EventScene *scene)
{
    g_motherZoneEvent6DSteps[scene->step](scene);
}
