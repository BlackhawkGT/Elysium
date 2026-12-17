#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoEvent3ESteps[];

/* 0x800FCA64 */
void PlayNinoEvent3E(EventScene *scene)
{
    g_ninoEvent3ESteps[scene->step](scene);
}
