#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_mandaEvent56Steps[];

/* 0x800F073C */
void PlayMandaEvent56(EventScene *scene)
{
    g_mandaEvent56Steps[scene->step](scene);
}
