#include "entity.h"
#include "angles.h"
#include "game_functions.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800EF4C4 */
void SpawnFourStalactitePieces(Model *self)
{
    Model *piece;
    signed char i;

    for (i = 0; i < 4; i++) {
        piece = CreateStageModel();
        if (piece != 0) {
            piece->flags = 1;
            piece->type = 0x3b;
            piece->subtype = 1;
            piece->variant = 0;
            piece->statsRow = 0;
            piece->spawn.settings.spawnSetting = 2;
            piece->rotation.roll = 0;
            piece->rotation.pitch = 0;
            piece->rotation.heading = i * ANGLE_90 + (NEXT_RANDOM2() & 0x1ff);
            piece->position.components.x.parts.units = self->position.components.x.parts.units;
            piece->position.components.y.parts.units = self->position.components.y.parts.units;
            piece->position.components.z.parts.units = self->position.components.z.parts.units;
            piece->velocity.y = -768;
            piece->velocity.z = -768;
        }
    }
}
