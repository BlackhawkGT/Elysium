#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaRuinsEvent0CSteps[];

/* 0x80103CBC */
void PlayMandaRuinsEvent0C(EventScene *scene)
{
    g_mandaRuinsEvent0CSteps[scene->step](scene);
}
