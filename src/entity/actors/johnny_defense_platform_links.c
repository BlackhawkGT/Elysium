#include "entity.h"
#include "game_globals.h"
#include "player.h"

/* 0x800F0490 */
Model *Johnny_DefensePlatform_GetLinkedModel(Actor *self)
{
    SmallEntity *unit;
    Model *model;

    unit = g_smallEntities + (self->spawn.settings.spawnSetting3 - SMALL_ENTITY_FIRST_INDEX);
    if (unit->flags & ENTITY_ACTIVE) {
        model = &g_models[*(signed char *)&unit->spawn.settings.spawnSetting - MODEL_FIRST_INDEX];
        if (model->flags & ENTITY_ACTIVE)
            return model;
    }
    return 0;
}
