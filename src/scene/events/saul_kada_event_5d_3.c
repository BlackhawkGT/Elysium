#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaEvent5DSteps[];

/* 0x800E75DC */
void PlaySaulKadaEvent5D(EventScene *scene)
{
    g_saulKadaEvent5DSteps[scene->step](scene);
}
