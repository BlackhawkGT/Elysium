#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_stage39Event05Steps[];

/* 0x800EB790 */
void PlayStage39Event05(EventScene *scene)
{
    g_stage39Event05Steps[scene->step](scene);
}
