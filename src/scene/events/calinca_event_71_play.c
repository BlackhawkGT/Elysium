#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calincaEvent71Steps[];

/* 0x800E7754 */
void PlayCalincaEvent71(EventScene *scene)
{
    g_calincaEvent71Steps[scene->step](scene);
}
