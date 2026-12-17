#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "galgalfummi.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_allocators.h"

/* 0x800F47A0 */
void Galgalfummi_SpawnGasCloud(Actor *self)
{
    SceneObject *object;
    uint32_t seed;
    GalgalfummiData *data;
    data = (GalgalfummiData *)&self->data;
    object = CreateStageObject();
    if (object != 0) {
        object->flags = 1;
        object->type = 0xb;
        object->spawnFlags |= 2;
        object->variant = 0;
        object->position.components.x.parts.units = self->position.components.x.parts.units;
        object->position.components.y.parts.units = self->position.components.y.parts.units - 384;
        object->position.components.z.parts.units = self->position.components.z.parts.units;
        object->rotation.pitch = 256;
        seed = NEXT_RANDOM2();
        object->rotation.heading = data->headingToTarget + (seed & 0x1ff) - 256;
        object->rotation.roll = 0;
        object->spawn.spawnSettings = 0x20;
    }
}
