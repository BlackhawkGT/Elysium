#include "entity_pool_updates.h"
#include "game_globals.h"

/* 0x8003C950 */
void UpdateMenuActors(void)
{
    for (g_currentActor = g_actors + 24; g_currentActor < g_actors + 32; ++g_currentActor) {
        if (((signed char)g_currentActor->flags & g_currentActor->engineFlags & ENGINE_UPDATE) != 0) {
            g_actorTypes[g_currentActor->type][g_currentActor->subtype](g_currentActor);
        }
    }
}

/* 0x8003CA10 */
void UpdateEffects(void)
{
    for (g_currentEffect = g_effects; g_currentEffect < g_effects + 16; ++g_currentEffect) {
        if (((signed char)g_currentEffect->flags & g_currentEffect->engineFlags & ENGINE_UPDATE) != 0) {
            FI_OBJECT_TURN(g_currentEffect, TURN_PLACE_FIXED, g_effectTypes[g_currentEffect->type](g_currentEffect)); /* frame interpolation */
        }
    }
}
