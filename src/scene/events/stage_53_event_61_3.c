#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_stage53Event61Steps[];

/* 0x800EC9E8 */
void PlayStage53Event61(EventScene *scene)
{
    g_stage53Event61Steps[scene->step](scene);
}
