#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent41Steps[];

/* 0x800FD0B8 */
void PlaySaulKadaRuinsEvent41(EventScene *scene)
{
    g_saulKadaRuinsEvent41Steps[scene->step](scene);
}
