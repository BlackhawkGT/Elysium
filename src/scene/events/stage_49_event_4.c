#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_stage49EventSteps[];

/* 0x800E72B0 */
void PlayStage49Event(EventScene *scene)
{
    g_stage49EventSteps[scene->step](scene);
}
