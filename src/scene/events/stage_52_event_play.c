#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_stage52EventSteps[];

/* 0x800EF8FC */
void PlayStage52Event(EventScene *scene)
{
    g_stage52EventSteps[scene->step](scene);
}
