#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_ninoEvent32Steps[];

/* 0x800F3C44 */
void PlayNinoEvent32(EventScene *scene)
{
    g_ninoEvent32Steps[scene->step](scene);
}
