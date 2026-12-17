#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calbaniaEvent23Steps[];

/* 0x800F8744 */
void PlayCalbaniaEvent23(EventScene *scene)
{
    g_calbaniaEvent23Steps[scene->step](scene);
}
