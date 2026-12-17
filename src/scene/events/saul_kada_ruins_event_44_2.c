#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent44Steps[];

/* 0x80102B38 */
void PlaySaulKadaRuinsEvent44(EventScene *scene)
{
    g_saulKadaRuinsEvent44Steps[scene->step](scene);
}
