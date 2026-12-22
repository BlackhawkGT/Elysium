#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_abandonedMineEvent54Steps[];

/* 0x800FED6C */
void PlayAbandonedMineEvent54(EventScene *scene)
{
    g_abandonedMineEvent54Steps[scene->step](scene);
}
