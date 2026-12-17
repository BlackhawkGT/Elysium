#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaEvent14Steps[];

/* 0x800F02E0 */
void PlayMandaEvent14(EventScene *scene)
{
    g_mandaEvent14Steps[scene->step](scene);
}
