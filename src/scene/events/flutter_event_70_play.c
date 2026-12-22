#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_flutterEvent70Steps[];

/* 0x800E760C */
void PlayFlutterEvent70(EventScene *scene)
{
    g_flutterEvent70Steps[scene->step](scene);
}
