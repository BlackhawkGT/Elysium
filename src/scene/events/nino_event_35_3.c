#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoEvent35Steps[];

/* 0x800FACE4 */
void PlayNinoEvent35(EventScene *scene)
{
    g_ninoEvent35Steps[scene->step](scene);
}
