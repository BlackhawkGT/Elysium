#include "event_scene.h"
#include "game_functions.h"
#include "message_data.h"
#include "stage57_scene.h"
#include "staff_roll_steps.h"

extern EventSceneStepFunc g_saulKadaRuinsEvent2ESteps[];

/* 0x800FC28C */
void PlaySaulKadaRuinsEvent2E(EventScene *scene)
{
    g_saulKadaRuinsEvent2ESteps[scene->step](scene);
}
