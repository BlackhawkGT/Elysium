#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_worldMapSteps[];

/* 0x800E7AA8 */
void PlayStage01Event(EventScene *scene)
{
    g_worldMapSteps[scene->step](scene);
}
