#include "tron_story.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "wrapped_weapon_updates.h"

/* 0x800E8220 */
void Tron_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_tronSulphurBottomCueScripts[self->variant](self, &g_eventScene);
}

/* 0x800E7DE4 */
void Tron_Ending_RunStep(Actor *self, void *context)
{
    g_tronEndingSteps[self->step](self, &g_eventScene);
}
