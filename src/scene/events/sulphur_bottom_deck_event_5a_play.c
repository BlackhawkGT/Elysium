#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_sulphurBottomDeckEvent5ASteps[];

/* 0x800F7378 */
void PlaySulphurBottomDeckEvent5A(EventScene *scene)
{
    g_sulphurBottomDeckEvent5ASteps[scene->step](scene);
}
