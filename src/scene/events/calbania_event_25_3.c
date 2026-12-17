#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calbaniaEvent25Steps[];

/* 0x80100704 */
void PlayCalbaniaEvent25(EventScene *scene)
{
    g_calbaniaEvent25Steps[scene->step](scene);
}
