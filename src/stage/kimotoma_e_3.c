#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "entity_allocators.h"

/* 0x800F8A58 */
void KimotomaE_SpawnGroundShockwaveAndOpenCell(SmallEntity *entity)
{
    short x = (entity->position.x & ~0x1FF) + 256, z = (entity->position.z & ~0x1FF) + 256;
    Model *model = CreateStageModel();
    if (model) {
        SceneObject *object;
        model->flags = ENTITY_ACTIVE;
        model->type = 0x11;
        model->variant = 0;
        model->spawnFlags |= 6;
        model->position.components.x.parts.units = entity->position.x;
        model->position.components.y.parts.units = entity->position.y;
        model->position.components.z.parts.units = entity->position.z;
        model->spawn.values.spawnValue = 0x100;
        *(signed char *)&model->spawn.settings.spawnSetting3 = -0x80;
        model->spawn.settings.spawnSetting4 = 8;
        object = CreateStageObject();
        if (object) {
            object->flags = ENTITY_ACTIVE;
            object->type = 3;
            object->variant = 8;
            object->spawn.settings.spawnSetting = 1;
            object->spawn.settings.spawnSetting2 = 0;
            object->spawnFlags |= 2;
            object->position = model->position;
        }
        MarkOpenMapCell(x, z);
    }
}
