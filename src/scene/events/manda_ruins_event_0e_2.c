#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaRuinsEvent0ESteps[];

/* 0x80101CF4 */
void PlayMandaRuinsEvent0E(EventScene *scene)
{
    g_mandaRuinsEvent0ESteps[scene->step](scene);
}
