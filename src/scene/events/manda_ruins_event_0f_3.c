#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaRuinsEvent0FSteps[];

/* 0x80104338 */
void PlayMandaRuinsEvent0F(EventScene *scene)
{
    g_mandaRuinsEvent0FSteps[scene->step](scene);
}
