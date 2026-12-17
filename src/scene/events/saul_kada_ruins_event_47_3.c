#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent47Steps[];

/* 0x80103C94 */
void PlaySaulKadaRuinsEvent47(EventScene *scene)
{
    g_saulKadaRuinsEvent47Steps[scene->step](scene);
}
