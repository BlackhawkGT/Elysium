#include "tron_story.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "state_tables.h"

extern ActorSceneFunc g_bluecherEndingSteps[];

/* 0x800E8A48 */
void Bluecher_Ending_RunStep(Actor *self, void *scene)
{
    g_bluecherEndingSteps[self->step](self, &g_eventScene);
}
