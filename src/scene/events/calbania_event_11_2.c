#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calbaniaEvent11Steps[];

/* 0x800E7C90 */
void PlayCalbaniaEvent11(EventScene *scene)
{
    g_calbaniaEvent11Steps[scene->step](scene);
}
