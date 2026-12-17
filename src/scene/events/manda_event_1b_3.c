#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaEvent1BSteps[];

/* 0x800F60F8 */
void PlayMandaEvent1B(EventScene *scene)
{
    g_mandaEvent1BSteps[scene->step](scene);
}
