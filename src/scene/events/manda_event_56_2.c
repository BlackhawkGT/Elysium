#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaEvent56Steps[];

/* 0x800F073C */
void PlayMandaEvent56(EventScene *scene)
{
    g_mandaEvent56Steps[scene->step](scene);
}
