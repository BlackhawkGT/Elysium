#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800ED570 */
void SpawnTravelingPulseGlow(Model *self)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x19;
        unit->subtype = 1;
        unit->spawnFlags |= SPAWN_LATE_UPDATE;
        unit->spawn.settings.spawnSetting = (char)NEXT_RANDOM2();
        unit->spawn.settings.spawnSetting2 = (char)(g_randomSeed >> 8);
        unit->spawn.settings.spawnSetting3 = ((uint8_t)(g_randomSeed >> 16) & 0xf) + 16;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units - 448;
        unit->position.z = self->position.components.z.parts.units;
    }
}
