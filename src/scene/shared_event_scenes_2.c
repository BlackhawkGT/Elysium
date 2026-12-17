#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_eventScene13Steps[];

/* 0x800EFB10 */
void RunEventScene13(EventScene *scene)
{
    g_eventScene13Steps[scene->step](scene);
}
