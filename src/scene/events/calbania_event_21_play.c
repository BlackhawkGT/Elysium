#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calbaniaEvent21Steps[];

/* 0x800FF55C */
void PlayCalbaniaEvent21(EventScene *scene)
{
    g_calbaniaEvent21Steps[scene->step](scene);
}
