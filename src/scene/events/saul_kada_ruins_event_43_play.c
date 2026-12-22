#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent43Steps[];

/* 0x80102120 */
void PlaySaulKadaRuinsEvent43(EventScene *scene)
{
    g_saulKadaRuinsEvent43Steps[scene->step](scene);
}
