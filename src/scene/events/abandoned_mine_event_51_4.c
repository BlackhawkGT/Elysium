#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_abandonedMineEvent51Steps[];

/* 0x800FDEFC */
void PlayAbandonedMineEvent51(EventScene *scene)
{
    g_abandonedMineEvent51Steps[scene->step](scene);
}
