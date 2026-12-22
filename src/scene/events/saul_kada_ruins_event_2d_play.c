#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent2DSteps[];

/* 0x800F3DB8 */
void PlaySaulKadaRuinsEvent2D(EventScene *scene)
{
    g_saulKadaRuinsEvent2DSteps[scene->step](scene);
}
