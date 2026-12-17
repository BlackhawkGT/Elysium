#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoEvent33Steps[];

/* 0x800FB5A0 */
void PlayNinoEvent33(EventScene *scene)
{
    g_ninoEvent33Steps[scene->step](scene);
}
