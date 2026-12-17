#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_flutterWeaponDevelopmentEventSteps[];

/* 0x800EE340 */
void RunFlutterAState(EventScene *scene)
{
    g_flutterWeaponDevelopmentEventSteps[scene->step](scene);
}
