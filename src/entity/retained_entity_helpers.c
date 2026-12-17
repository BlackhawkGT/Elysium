#include "entity.h"
#include "game_functions.h"
#include "entity_allocators.h"

/* 0x800E8A50 */
void *GetEntityPositionByHandle(unsigned handle)
{
    return (uint8_t *)GetEntityByHandle(handle) + sizeof(EntityHeader);
}

/* 0x800E9538 */
void SpawnCommonUnitAtEntityOffset(EntityBody *source, uint32_t xOffset, uint32_t yOffset, uint32_t zOffset)
{
    Unit *unit = CreateCommonUnit();

    if (unit != 0) {
        unit->flags = 3;
        unit->type = 0;
        unit->variant = 0;
        unit->spawnFlags |= 2;
        unit->position.x = (uint16_t)source->position.components.x.parts.units + xOffset;
        unit->position.y = (uint16_t)source->position.components.y.parts.units + yOffset;
        unit->position.z = (uint16_t)source->position.components.z.parts.units + zOffset;
        unit->spawn.values.spawnValue = 0x80;
    }
}
