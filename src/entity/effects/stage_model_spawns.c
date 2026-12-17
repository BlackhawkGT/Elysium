#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "entity_allocators.h"

/* 0x800EB28C */
void SeraSecondFormScene_SpawnSparksAboveSelf(EntityBody *self)
{
    Model *spawned;
    uint16_t x;
    uint16_t z;

    spawned = CreateStageModel();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x64;
        spawned->variant = 4;
        spawned->spawnFlags |= SPAWN_LATE_UPDATE;
        spawned->statsRow = 2;
        x = self->position.components.x.parts.units;
        spawned->position.components.y.parts.units = -100;
        spawned->position.components.x.parts.units = x;
        z = self->position.components.z.parts.units;
        spawned->spawn.settings.spawnSetting = 0;
        spawned->spawn.settings.spawnSetting2 = 0;
        spawned->spawn.settings.spawnSetting3 = 31;
        spawned->spawn.settings.spawnSetting4 = 0;
        spawned->position.components.z.parts.units = z;
    }
}
