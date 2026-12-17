#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoRuinsEvent15Steps[];

/* 0x800F6568 */
void PlayNinoRuinsEvent15(EventScene *scene)
{
    g_ninoRuinsEvent15Steps[scene->step](scene);
}
