#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoEvent32Steps[];

/* 0x800F3C44 */
void PlayNinoEvent32(EventScene *scene)
{
    g_ninoEvent32Steps[scene->step](scene);
}
