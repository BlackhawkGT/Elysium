#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_flutterEvent74Steps[];

/* 0x800E76D0 */
void PlayFlutterEvent74(EventScene *scene)
{
    g_flutterEvent74Steps[scene->step](scene);
}
