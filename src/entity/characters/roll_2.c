#include "roll_flying_ship_dock_dispatch.h"
#include "tron_story.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "state_tables.h"

/* 0x800E9A6C */
void Roll_FlyingShipDockScene_RunVariant(Actor *self)
{
    if (self->variant == 0) {
        Roll_FlyingShipDockScene_RunTalkStep(self);
        return;
    }
    Roll_FlyingShipDockScene_RunWalkAwayStep(self);
}

extern ActorSceneFunc g_rollEndingSteps[];

/* 0x800E7700 */
void Roll_Ending_RunStep(Actor *self, void *context)
{
    g_rollEndingSteps[self->step](self, &g_eventScene);
}

extern ActorSceneFunc g_rollSulphurBottomVariants[];

/* 0x800E7D4C */
void Roll_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_rollSulphurBottomVariants[self->variant](self, &g_eventScene);
}
