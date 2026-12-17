#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_forbiddenIslandEvent29Steps[];

/* 0x800FA980 */
void PlayForbiddenIslandEvent29(EventScene *scene)
{
    g_forbiddenIslandEvent29Steps[scene->step](scene);
}
