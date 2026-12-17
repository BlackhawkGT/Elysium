#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_abandonedMineEvent53Steps[];

/* 0x800FE9E0 */
void PlayAbandonedMineEvent53(EventScene *scene)
{
    g_abandonedMineEvent53Steps[scene->step](scene);
}
