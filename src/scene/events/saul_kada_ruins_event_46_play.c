#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent46Steps[];

/* 0x801038A0 */
void PlaySaulKadaRuinsEvent46(EventScene *scene)
{
    g_saulKadaRuinsEvent46Steps[scene->step](scene);
}
