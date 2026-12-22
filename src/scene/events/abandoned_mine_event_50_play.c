#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_abandonedMineEvent50Steps[];

/* 0x800FD44C */
void PlayAbandonedMineEvent50(EventScene *scene)
{
    g_abandonedMineEvent50Steps[scene->step](scene);
}
