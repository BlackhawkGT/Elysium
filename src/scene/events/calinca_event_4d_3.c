#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaEvent4DSteps[];

/* 0x800E7A1C */
void PlayCalincaEvent4D(EventScene *scene)
{
    g_calincaEvent4DSteps[scene->step](scene);
}
