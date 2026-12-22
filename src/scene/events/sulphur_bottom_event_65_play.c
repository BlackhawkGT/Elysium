#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_sulphurBottomEvent65Steps[];

/* 0x800EAFE4 */
void PlaySulphurBottomEvent65(EventScene *scene)
{
    g_sulphurBottomEvent65Steps[scene->step](scene);
}
