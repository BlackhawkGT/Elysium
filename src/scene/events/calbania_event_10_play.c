#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calbaniaEvent10Steps[];

/* 0x800E782C */
void PlayCalbaniaEvent10(EventScene *scene)
{
    g_calbaniaEvent10Steps[scene->step](scene);
}
