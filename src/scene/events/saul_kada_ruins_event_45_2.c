#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent45Steps[];

/* 0x80103298 */
void PlaySaulKadaRuinsEvent45(EventScene *scene)
{
    g_saulKadaRuinsEvent45Steps[scene->step](scene);
}
