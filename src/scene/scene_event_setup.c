#include "compact_scene_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_records.h"
#include "scalar_types.h"
#include "entity_allocators.h"

/* 0x80100800 */
void SaulKadaRuinsC_SpawnMotherZoneKey(SmallEntity *self)
{
    Model *model;
    ++self->state;
    *(volatile uint8_t *)&KEY_MODEL_SPAWNER_WORK(self)->lastSpot = 255;
    model = CreateStageModel();
    if (model) {
        model->flags = 1;
        model->type = 0x40;
        model->subtype = 3;
        model->variant = 0;
        model->statsRow = 0;
        model->rotation.roll = 0;
        model->rotation.pitch = 0;
        model->rotation.heading = 0;
        model->spawn.settings.spawnSetting = 1;
        model->position.components.x.value = 0xef000000;
        model->position.components.y.value = 0x00800000;
        model->position.components.z.value = 0x11000000;
        KEY_MODEL_SPAWNER_WORK(self)->model = (EntityBody *)model;
    }
}
