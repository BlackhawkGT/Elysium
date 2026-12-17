#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent2CSteps[];

/* 0x800FC0C8 */
void PlaySaulKadaRuinsEvent2C(EventScene *scene)
{
    g_saulKadaRuinsEvent2CSteps[scene->step](scene);
}
