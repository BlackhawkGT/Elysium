#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent63Steps[];

/* 0x800F8004 */
void PlaySaulKadaRuinsEvent63(EventScene *scene)
{
    g_saulKadaRuinsEvent63Steps[scene->step](scene);
}
