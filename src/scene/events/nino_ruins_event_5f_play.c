#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_ninoRuinsEvent5FSteps[];

/* 0x800E8198 */
void PlayNinoRuinsEvent5F(EventScene *scene)
{
    g_ninoRuinsEvent5FSteps[scene->step](scene);
}
