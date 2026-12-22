#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_sulphurBottomDeckEvent5BSteps[];

/* 0x800F7884 */
void PlaySulphurBottomDeckEvent5B(EventScene *scene)
{
    g_sulphurBottomDeckEvent5BSteps[scene->step](scene);
}
