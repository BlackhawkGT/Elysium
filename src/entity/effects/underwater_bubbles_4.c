#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "nino_ruins_bubbles.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_allocators.h"

/* 0x800F6BF0 */
void SpawnUnderwaterBubblesFromPlacement(BubblePlacement *placement)
{
    Model *model = CreateStageModel();
    if (model) {
        model->flags = 1;
        model->spawnFlags |= 6;
        model->type = 0x48;
        model->subtype = 0;
        model->variant = 0;
        model->position.components.x.parts.units = placement->x;
        model->position.components.y.parts.units = placement->y;
        model->position.components.z.parts.units = placement->z;
        model->rotation.pitch = 0;
        model->rotation.heading = placement->heading;
        model->rotation.roll = 0;
        model->velocity.z = -(unsigned short)placement->speed;
        model->spawn.settings.spawnSetting = placement->setting;
        model->spawn.settings.spawnSetting2 = ((uint8_t)NEXT_RANDOM2() & 15) + 16;
        model->spawn.settings.spawnSetting3 = ((uint8_t)NEXT_RANDOM2() & 3) + 4;
    }
}
