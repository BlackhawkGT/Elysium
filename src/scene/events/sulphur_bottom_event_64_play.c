#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_sulphurBottomEvent64Steps[];

/* 0x800EA4A0 */
void PlaySulphurBottomEvent64(EventScene *scene)
{
    g_sulphurBottomEvent64Steps[scene->step](scene);
}
