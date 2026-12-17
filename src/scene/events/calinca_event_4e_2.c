#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaEvent4ESteps[];

/* 0x800E7884 */
void PlayCalincaEvent4E(EventScene *scene)
{
    g_calincaEvent4ESteps[scene->step](scene);
}
