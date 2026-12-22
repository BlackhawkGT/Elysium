#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_calincaRuinsEvent49Steps[];

/* 0x80100AF8 */
void PlayCalincaRuinsEvent49(EventScene *scene)
{
    g_calincaRuinsEvent49Steps[scene->step](scene);
}
