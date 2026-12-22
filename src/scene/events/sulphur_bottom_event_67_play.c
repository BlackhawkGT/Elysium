#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_sulphurBottomEvent67Steps[];

/* 0x800EBC24 */
void PlaySulphurBottomEvent67(EventScene *scene)
{
    g_sulphurBottomEvent67Steps[scene->step](scene);
}
