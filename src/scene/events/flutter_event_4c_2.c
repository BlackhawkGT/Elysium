#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_flutterEvent4CSteps[];

/* 0x800E7CA0 */
void PlayFlutterEvent4C(EventScene *scene)
{
    g_flutterEvent4CSteps[scene->step](scene);
}
