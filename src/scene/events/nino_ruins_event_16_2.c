#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoRuinsEvent16Steps[];

/* 0x800F6B54 */
void PlayNinoRuinsEvent16(EventScene *scene)
{
    g_ninoRuinsEvent16Steps[scene->step](scene);
}
