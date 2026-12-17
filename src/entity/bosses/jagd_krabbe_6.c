#include "callbacks_entity.h"
#include "drache_ships.h"
#include "drill_bon_steps.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_car_core.h"
#include "jagd_krabbe.h"
#include "minimap_runtime_state.h"
#include "model_part_group.h"
#include "player_position_words.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "units.h"
#include "weapon_functions.h"
#include "wojigairon_attack_tables.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800EF27C */
void JagdKrabbe_SpawnPartEffects(Actor *self, uint32_t part)
{
    JagdKrabbeData *data = JAGD_KRABBE_DATA(self);
    PartPosition *partPoint;
    Model *effect;
    partPoint = &((ModelPartGroup *)GetModelPartGroup(self, part >> 2))->positions[part & 3];
    switch (data->battleData.defeat.partEffectActive[part]) {
        case 0:
            return;
        case 1:
            effect = CreateCommonModel();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 7;
                effect->variant = 0;
                effect->spawnFlags |= 2;
                effect->position.components.x.parts.units = (NEXT_RANDOM2() & 0x7f) + (uint16_t)-64 + partPoint->x;
                effect->position.components.y.parts.units = (NEXT_RANDOM2() & 0x7f) + (uint16_t)-64 + partPoint->y;
                effect->position.components.z.parts.units = (NEXT_RANDOM2() & 0x7f) + (uint16_t)-64 + partPoint->z;
                effect->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 96;
                effect->spawn.values.spawnValue2 = 0;
            }
            break;
        case 13:
            effect = CreateCommonModel();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 7;
                effect->variant = 0;
                effect->spawnFlags |= 2;
                effect->position.components.x.parts.units = partPoint->x;
                effect->position.components.y.parts.units = partPoint->y;
                effect->position.components.z.parts.units = partPoint->z;
                effect->spawn.values.spawnValue = (NEXT_RANDOM2() & 0x1f) + 144;
                effect->spawn.values.spawnValue2 = 0;
            }
            self->parts[part].display |= PART_HIDDEN;
            data->battleData.defeat.partEffectActive[part] = 0;
            return;
    }
    data->battleData.defeat.partEffectActive[part]++;
    partPoint->blend = (uint16_t)data->battleData.defeat.partEffectActive[part] + 0x12 | 0x4200;
}
