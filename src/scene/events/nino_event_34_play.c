#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"

extern EventSceneStepFunc g_ninoEvent34Steps[];

/* 0x800FBA1C */
void PlayNinoEvent34(EventScene *scene)
{
    g_ninoEvent34Steps[scene->step](scene);
}
