#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent2FSteps[];

/* 0x800F4388 */
void PlaySaulKadaRuinsEvent2F(EventScene *scene)
{
    g_saulKadaRuinsEvent2FSteps[scene->step](scene);
}
