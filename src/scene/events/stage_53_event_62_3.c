#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_stage53Event62Steps[];

/* 0x800ECFE8 */
void PlayStage53Event62(EventScene *scene)
{
    g_stage53Event62Steps[scene->step](scene);
}
