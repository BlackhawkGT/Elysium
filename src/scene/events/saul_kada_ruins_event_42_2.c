#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent42Steps[];

/* 0x80101A3C */
void PlaySaulKadaRuinsEvent42(EventScene *scene)
{
    g_saulKadaRuinsEvent42Steps[scene->step](scene);
}
