#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_doorScene0Steps[];

/* 0x800EE824 */
void RunDoorScene0(EventScene *scene)
{
    g_doorScene0Steps[scene->step](scene);
}
