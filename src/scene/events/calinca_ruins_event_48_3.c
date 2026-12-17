#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_calincaRuinsEvent48Steps[];

/* 0x800FC83C */
void PlayCalincaRuinsEvent48(EventScene *scene)
{
    g_calincaRuinsEvent48Steps[scene->step](scene);
}
