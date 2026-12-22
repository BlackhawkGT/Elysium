#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calincaRuinsEvent4ASteps[];

/* 0x80100ED4 */
void PlayCalincaRuinsEvent4A(EventScene *scene)
{
    g_calincaRuinsEvent4ASteps[scene->step](scene);
}
