#include "collision_links.h"
#include "entity.h"
#include "entity_lifetime_functions.h"
#include "game_functions.h"
#include "game_globals.h"

/* 0x8001FC80 */
EntityPosition *GetLiveEntityPosition(unsigned handle)
{
    unsigned pool = GetEntityPool(handle);
    handle -= pool;
    switch (pool) {
        case 0x10:
            if ((int32_t)(g_effectLiveMask << handle) < 0) {
                return &g_effects[handle].position.components;
            }
            break;
        case 0x20:
            if ((int32_t)(g_actorLiveMask << handle) < 0) {
                return &g_actors[handle].position.components;
            }
            break;
        case 0x40:
            if ((int32_t)(g_objectLiveMask << handle) < 0) {
                return &g_objects[handle].position.components;
            }
            break;
        case 0x60:
            if ((g_modelLiveMasks[handle >> 5] << handle) < 0) {
                return &g_models[handle].position.components;
            }
            break;
        /* The player, units and small entities are not looked up here. */
        case 0:
        case 0xa0:
        case 0xe0:
            break;
    }
    return 0;
}
