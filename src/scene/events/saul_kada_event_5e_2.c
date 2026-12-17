#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaEvent5ESteps[];

/* 0x800E7C54 */
void PlaySaulKadaEvent5E(EventScene *scene)
{
    g_saulKadaEvent5ESteps[scene->step](scene);
}
