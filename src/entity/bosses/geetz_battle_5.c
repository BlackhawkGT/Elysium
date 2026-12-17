#include "game_functions.h"
#include "entity.h"
#include "scalar_types.h"
#include "random.h"
#include "game_globals.h"
#include "entity_allocators.h"

/* 0x800EC218 */
void GeetzBattle_SpawnScatteredExplosion(Actor *self)
{
    Model *model;
    short position[3];

    model = CreateCommonModel();
    if (model != 0) {
        position[0] = ((NEXT_RANDOM2() & 0xff) - 128) + self->position.components.x.parts.units;
        position[1] = self->position.components.y.parts.units + (((NEXT_RANDOM2() & 0xff00) >> 8) - 128) - 192;
        position[2] = self->position.components.z.parts.units + (((NEXT_RANDOM2() >> 16) & 0xff) - 128);
        model->spawnFlags |= 2;
        model->flags = 1;
        model->type = 7;
        model->variant = 0;
        model->position.components.x.parts.units = position[0];
        model->position.components.y.parts.units = position[1];
        model->position.components.z.parts.units = position[2];
        model->spawn.values.spawnValue = 64;
        model->spawn.values.spawnValue2 = 0;
    }
}
