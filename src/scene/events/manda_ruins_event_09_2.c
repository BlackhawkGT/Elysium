#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_mandaRuinsEvent09Steps[];

/* 0x8010115C */
void PlayMandaRuinsEvent09(EventScene *scene)
{
    g_mandaRuinsEvent09Steps[scene->step](scene);
}
