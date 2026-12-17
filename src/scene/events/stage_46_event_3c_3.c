#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_stage46Event3CSteps[];

/* 0x800E7BC0 */
void PlayStage46Event3C(EventScene *scene)
{
    g_stage46Event3CSteps[scene->step](scene);
}
