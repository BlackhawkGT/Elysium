#include "entity.h"
#include "game_globals.h"
#include "johnny_defense_platform_data.h"
#include "player.h"

/* 0x800EFB3C */
void Johnny_DefensePlatform_DropLinkedModel(Actor *self, JohnnyDefensePlatformData *data)
{
    Model *model;
    if ((data->status & JOHNNY_DEFENSE_PLATFORM_CARRYING) != 0) {
        model = &g_models[data->target - MODEL_FIRST_INDEX];
        if ((model->flags & ENTITY_ACTIVE) != 0 && (signed char)model->spawn.settings.spawnSetting2 == 0) {
            model->spawn.settings.spawnSetting = 2;
            model->velocity.y = -512;
            model->velocity.z = -256;
        }
    }
}
