#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaEvent4FSteps[];

/* 0x800EFF58 */
void PlayCalincaEvent4F(EventScene *scene)
{
    g_calincaEvent4FSteps[scene->step](scene);
}
