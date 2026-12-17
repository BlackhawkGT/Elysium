#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaEvent1CSteps[];

/* 0x800F7390 */
void PlayMandaEvent1C(EventScene *scene)
{
    g_mandaEvent1CSteps[scene->step](scene);
}
