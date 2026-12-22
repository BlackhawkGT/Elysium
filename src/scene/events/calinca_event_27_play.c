#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calincaEvent27Steps[];

/* 0x800E7AEC */
void PlayCalincaEvent27(EventScene *scene)
{
    g_calincaEvent27Steps[scene->step](scene);
}
