#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x800EF2EC */
void BonneDrache_SpawnAttachedRisingSmoke(Model *parent)
{
    Model *smoke = CreateStageModel();
    if (smoke) {
        smoke->flags = 1;
        smoke->spawnFlags |= 2;
        smoke->type = 3;
        smoke->variant = 0x1b;
        smoke->statsRow = 0;
        smoke->position.components.x.parts.units = parent->position.components.x.parts.units;
        smoke->position.components.y.parts.units = parent->position.components.y.parts.units;
        smoke->position.components.z.parts.units = parent->position.components.z.parts.units;
        smoke->spawn.settings.spawnSetting = 0;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->spawn.values.spawnValue2 = 60;
        FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)parent;
    }
}
