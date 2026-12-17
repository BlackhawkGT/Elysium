#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "player.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x800FDAB8 */
void SaulKadaRuinsEvent41_SpawnSmoke(PositionSpot *position)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->spawnFlags |= 2;
        model->type = 3;
        model->variant = 0xf;
        model->position.components.x.parts.units = position->x;
        model->position.components.y.parts.units = position->y;
        model->position.components.z.parts.units = position->z;
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0;
        model->spawn.values.spawnValue2 = 0x46;
    }
}
