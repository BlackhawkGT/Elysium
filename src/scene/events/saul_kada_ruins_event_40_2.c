#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent40Steps[];

/* 0x800FC798 */
void PlaySaulKadaRuinsEvent40(EventScene *scene)
{
    g_saulKadaRuinsEvent40Steps[scene->step](scene);
}
