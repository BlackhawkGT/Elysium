#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calbaniaEvent22Steps[];

/* 0x800FFAE0 */
void PlayCalbaniaEvent22(EventScene *scene)
{
    g_calbaniaEvent22Steps[scene->step](scene);
}
