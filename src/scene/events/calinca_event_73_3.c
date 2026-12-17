#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaEvent73Steps[];

/* 0x800E7C2C */
void PlayCalincaEvent73(EventScene *scene)
{
    g_calincaEvent73Steps[scene->step](scene);
}
