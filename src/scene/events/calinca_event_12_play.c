#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calincaEvent12Steps[];

/* 0x800E77B4 */
void PlayCalincaEvent12(EventScene *scene)
{
    g_calincaEvent12Steps[scene->step](scene);
}
