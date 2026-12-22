#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_stage53Event60Steps[];

/* 0x800EC390 */
void PlayStage53Event60(EventScene *scene)
{
    g_stage53Event60Steps[scene->step](scene);
}
