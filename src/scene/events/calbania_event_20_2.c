#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calbaniaEvent20Steps[];

/* 0x800FE378 */
void PlayCalbaniaEvent20(EventScene *scene)
{
    g_calbaniaEvent20Steps[scene->step](scene);
}
