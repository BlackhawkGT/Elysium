#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_forbiddenIslandEvent2ASteps[];

/* 0x800F0FAC */
void PlayForbiddenIslandEvent2A(EventScene *scene)
{
    g_forbiddenIslandEvent2ASteps[scene->step](scene);
}
