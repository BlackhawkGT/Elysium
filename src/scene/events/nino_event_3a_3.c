#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoEvent3ASteps[];

/* 0x800FC0B4 */
void PlayNinoEvent3A(EventScene *scene)
{
    g_ninoEvent3ASteps[scene->step](scene);
}
