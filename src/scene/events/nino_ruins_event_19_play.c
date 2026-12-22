#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_ninoRuinsEvent19Steps[];

/* 0x800F7554 */
void PlayNinoRuinsEvent19(EventScene *scene)
{
    g_ninoRuinsEvent19Steps[scene->step](scene);
}
