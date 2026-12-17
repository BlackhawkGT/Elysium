#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_stage03EventSteps[];

/* 0x800F2800 */
void PlayStage03Event(EventScene *scene)
{
    g_stage03EventSteps[scene->step](scene);
}
