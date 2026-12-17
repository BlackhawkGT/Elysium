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

/* 0x800F8764 */
void KimotomaE_SpawnGlowWallAt(int16_t *position, unsigned value)
{
    Model *model = CreateStageModel();
    if (model) {
        model->flags = ENTITY_ACTIVE;
        model->type = 0x1c;
        model->subtype = 0;
        model->variant = 0;
        model->spawnFlags |= SPAWN_LATE_UPDATE;
        model->position.components.x.parts.units = position[0];
        model->position.components.y.parts.units = position[1];
        model->position.components.z.parts.units = position[2];
        model->rotation.heading = ANGLE_270;
        model->spawn.values.spawnValue = value;
    }
}
