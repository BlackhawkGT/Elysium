#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_ninoRuinsEvent17Steps[];

/* 0x800F7018 */
void PlayNinoRuinsEvent17(EventScene *scene)
{
    g_ninoRuinsEvent17Steps[scene->step](scene);
}
