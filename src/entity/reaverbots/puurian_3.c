#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"

/* 0x800F57A0 */
void Puurian_SpawnExplosionAlongPart(Actor *self)
{
    short pos[3];
    Model *model;
    GetPointAlongModelPart(self, 1, 128, pos);
    pos[0] += (NEXT_RANDOM2() & 0x7f) - 64;
    pos[1] += ((NEXT_RANDOM2() & 0x7f0) >> 4) - 64;
    pos[2] += ((NEXT_RANDOM2() & 0x7f00) >> 8) - 64;
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 7;
        model->variant = 0;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = pos[0];
        model->position.components.y.parts.units = pos[1];
        model->position.components.z.parts.units = pos[2];
        model->spawn.values.spawnValue = 0x40;
        model->spawn.values.spawnValue2 = 0;
    }
}
