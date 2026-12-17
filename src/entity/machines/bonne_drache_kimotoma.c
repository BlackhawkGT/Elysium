#include "scalar_types.h"
#include "entity.h"
#include "event_scene.h"
#include "game_globals.h"
#include "bonne_drache_kimotoma_states.h"

/* 0x800F7268 */
void BonneDrache_Kimotoma_RunVariant(Model *self)
{
    if (!self->variant) {
        BonneDrache_Kimotoma_LandOnFloor(self, &g_eventScene);
    } else {
        BonneDrache_Kimotoma_AccelerateUp(self, &g_eventScene);
    }
}
