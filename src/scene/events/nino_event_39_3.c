#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_ninoEvent39Steps[];

/* 0x800FBDDC */
void PlayNinoEvent39(EventScene *scene)
{
    g_ninoEvent39Steps[scene->step](scene);
}
