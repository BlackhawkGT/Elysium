#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calbaniaEvent1ESteps[];

/* 0x800FD490 */
void PlayCalbaniaEvent1E(EventScene *scene)
{
    g_calbaniaEvent1ESteps[scene->step](scene);
}
