#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaEvent55Steps[];

/* 0x800F0830 */
void PlayCalincaEvent55(EventScene *scene)
{
    g_calincaEvent55Steps[scene->step](scene);
}
