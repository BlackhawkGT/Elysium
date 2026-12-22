#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calbaniaEvent1DSteps[];

/* 0x800FCAE0 */
void PlayCalbaniaEvent1D(EventScene *scene)
{
    g_calbaniaEvent1DSteps[scene->step](scene);
}
