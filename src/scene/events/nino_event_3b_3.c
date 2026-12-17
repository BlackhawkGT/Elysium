#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoEvent3BSteps[];

/* 0x800FCC2C */
void PlayNinoEvent3B(EventScene *scene)
{
    g_ninoEvent3BSteps[scene->step](scene);
}
