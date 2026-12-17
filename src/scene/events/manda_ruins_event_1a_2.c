#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaRuinsEvent1ASteps[];

/* 0x80102308 */
void PlayMandaRuinsEvent1A(EventScene *scene)
{
    g_mandaRuinsEvent1ASteps[scene->step](scene);
}
