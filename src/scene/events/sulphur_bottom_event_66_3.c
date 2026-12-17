#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_sulphurBottomEvent66Steps[];

/* 0x800EB604 */
void PlaySulphurBottomEvent66(EventScene *scene)
{
    g_sulphurBottomEvent66Steps[scene->step](scene);
}
