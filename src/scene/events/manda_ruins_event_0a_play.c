#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_mandaRuinsEvent0ASteps[];

/* 0x8010179C */
void PlayMandaRuinsEvent0A(EventScene *scene)
{
    g_mandaRuinsEvent0ASteps[scene->step](scene);
}
