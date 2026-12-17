#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_motherZoneEvent75Steps[];

/* 0x800F81D0 */
void PlayMotherZoneEvent75(EventScene *scene)
{
    g_motherZoneEvent75Steps[scene->step](scene);
}
