#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaRuinsEvent4BSteps[];

/* 0x80101264 */
void PlayCalincaRuinsEvent4B(EventScene *scene)
{
    g_calincaRuinsEvent4BSteps[scene->step](scene);
}
