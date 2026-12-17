#include "tron_story.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_macros.h"
#include "state_tables.h"

extern ActorSceneFunc g_bluecherSulphurBottomVariants[];

/* 0x800E88BC */
void Bluecher_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_bluecherSulphurBottomVariants[self->variant](self, &g_eventScene);
}
