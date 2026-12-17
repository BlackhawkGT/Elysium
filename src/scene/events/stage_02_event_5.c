#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_stage02EventSteps[];

/* 0x800EF1A8 */
void PlayStage02Event(EventScene *scene)
{
    g_stage02EventSteps[scene->step](scene);
}
