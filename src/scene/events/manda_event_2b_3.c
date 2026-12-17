#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaEvent2BSteps[];

/* 0x800E8594 */
void PlayMandaEvent2B(EventScene *scene)
{
    g_mandaEvent2BSteps[scene->step](scene);
}
