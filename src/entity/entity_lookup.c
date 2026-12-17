#include "game_functions.h"
#include "game_globals.h"

/* 0x8003E43C */
void *GetEntityByHandle(unsigned value)
{
    uint8_t *result = 0;
    switch (GetEntityPool(value)) {
        case 0:
            result = (uint8_t *)&g_player;
            break;
        case 0x10:
            result = (uint8_t *)g_effects + (value - EFFECT_FIRST_INDEX) * sizeof(Effect);
            break;
        case 0x20:
            result = (uint8_t *)g_actors + (value - ACTOR_FIRST_INDEX) * sizeof(Actor);
            break;
        case 0x40:
            result = (uint8_t *)g_objects + (value - OBJECT_FIRST_INDEX) * sizeof(SceneObject);
            break;
        case 0x60:
            result = (uint8_t *)g_models + (value - MODEL_FIRST_INDEX) * sizeof(Model);
            break;
        case 0xA0:
            result = (uint8_t *)g_units + (value - UNIT_FIRST_INDEX) * sizeof(Unit);
            break;
        case 0xE0:
            result = (uint8_t *)g_smallEntities + (value - SMALL_ENTITY_FIRST_INDEX) * sizeof(SmallEntity);
            break;
    }
    return result;
}
