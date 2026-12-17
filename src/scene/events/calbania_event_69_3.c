#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calbaniaEvent69Steps[];

/* 0x800FF338 */
void PlayCalbaniaEvent69(EventScene *scene)
{
    g_calbaniaEvent69Steps[scene->step](scene);
}
