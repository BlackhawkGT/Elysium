#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"

/* 0x80045168 */
uint32_t UpdateOffscreenFlag(Actor *entity, uint32_t distance)
{
    if (entity->engineFlags & ENGINE_ALWAYS_IN_VIEW)
        return 0;
    if (IsOffScreenAndFar(&entity->position.coordinates, distance) != 0) {
        entity->engineFlags |= ENGINE_OUT_OF_VIEW;
        return 0xffffffff;
    }
    entity->engineFlags &= ~ENGINE_OUT_OF_VIEW;
    return 0;
}
