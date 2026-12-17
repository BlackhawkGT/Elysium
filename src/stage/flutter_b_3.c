#include "entity.h"
#include "entity_spawn.h"
#include "entity_allocators.h"

/* 0x800E759C */
void SpawnFlutterRoomModel(EntitySpawn *placement)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = placement->flags;
        *(uint32_t *)&model->type = *(uint32_t *)&placement->type;
        model->spawn.spawnSettings = *(uint32_t *)&placement->settings;
        model->position.components.x.value = (int)placement->x << 16;
        model->position.components.y.value = (int)placement->y << 16;
        model->position.components.z.value = (int)placement->z << 16;
        model->rotation.heading = placement->heading;
        model->rotation.roll = 0;
        model->rotation.pitch = 0;
    }
}
