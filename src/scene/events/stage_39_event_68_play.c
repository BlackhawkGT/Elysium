#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_stage39Event68Steps[];

/* 0x800ECC14 */
void PlayStage39Event68(EventScene *scene)
{
    g_stage39Event68Steps[scene->step](scene);
}
