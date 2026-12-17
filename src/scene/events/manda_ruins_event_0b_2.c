#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaRuinsEvent0BSteps[];

/* 0x8010360C */
void PlayMandaRuinsEvent0B(EventScene *scene)
{
    g_mandaRuinsEvent0BSteps[scene->step](scene);
}
