#include "forbidden_island_storm_states.h"
#include "game_functions.h"
#include "angles.h"
#include "entity_allocators.h"

/* 0x800E8C64 */
void UpdateForbiddenIslandStorm(Model *self)
{
    g_forbiddenIslandStormStates[self->state](self, &self->matrix);
}

/* 0x800E8D64 */
void ForbiddenIslandStorm_RunVariant(Model *self, void *data)
{
    g_forbiddenIslandStormVariants[self->variant](self, data);
}

/* 0x800E8CA0 */
void ForbiddenIslandStorm_Init(Model *self, void *data)
{
    Model *copy;
    uint16_t *ringAngles = data;
    int ring;
    int32_t angle;
    uint16_t *slot;

    for (ring = 7, slot = &ringAngles[7], angle = ANGLE_315; ring >= 0; ring--, angle -= ANGLE_45) {
        *slot-- = angle;
    }
    if (self->variant == 0) {
        copy = CreateStageModel();
        if (copy != 0) {
            copy->flags = 1;
            copy->type = self->type;
            copy->spawnFlags |= SPAWN_LATE_UPDATE;
            copy->variant = 1;
            copy->position = self->position;
            copy->spawn.spawnSettings = self->spawn.spawnSettings;
        }
    }
    self->state = 1;
    ForbiddenIslandStorm_RunVariant(self, ringAngles);
}
