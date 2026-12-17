#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaEvent58Steps[];

/* 0x800F73AC */
void PlaySaulKadaEvent58(EventScene *scene)
{
    g_saulKadaEvent58Steps[scene->step](scene);
}
