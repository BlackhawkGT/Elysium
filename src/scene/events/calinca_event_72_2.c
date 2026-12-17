#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaEvent72Steps[];

/* 0x800E7CD4 */
void PlayCalincaEvent72(EventScene *scene)
{
    g_calincaEvent72Steps[scene->step](scene);
}
