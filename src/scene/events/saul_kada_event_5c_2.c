#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaEvent5CSteps[];

/* 0x800E7FB0 */
void PlaySaulKadaEvent5C(EventScene *scene)
{
    g_saulKadaEvent5CSteps[scene->step](scene);
}
