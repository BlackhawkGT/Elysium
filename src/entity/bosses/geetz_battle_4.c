#include "entity.h"
#include "scene_objects.h"
#include "balfura_geetz_gatz_data.h"
#include "entity_stats.h"
#include "game_functions.h"
#include "geetz_battle_projectile_calls.h"
#include "random.h"
#include "struct_copies.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800EBFE8 */
void GeetzBattle_SpawnObjectFromSidePart(Actor *self, int side)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts;
    SceneObject *object;
    short spread;
    PaddedShortVector spawnPoint;
    PaddedShortVector point;

    parts = data->sideParts;
    object = CreateStageObject();
    if (object != 0) {
        spread = (96 - (parts->shotSpread >> 3)) - (NEXT_RANDOM2() & 0x3f);
        if (side == 0) {
            point.x = -192;
            point.y = 24;
            point.z = -192;
            TransformPointByModelPart(self, 4, &point, &spawnPoint);
        } else {
            point.x = 192;
            point.y = 24;
            point.z = -192;
            TransformPointByModelPart(self, 5, &point, &spawnPoint);
            spread = -spread;
        }
        object->flags = 1;
        object->type = 0x30;
        object->variant = 0;
        object->spawnFlags |= 2;
        object->position.components.x.parts.units = spawnPoint.x;
        object->position.components.y.parts.units = spawnPoint.y;
        object->position.components.z.parts.units = spawnPoint.z;
        /* The -24 pitch offset wraps within 16 bits. */
        object->rotation.pitch = (((NEXT_RANDOM2() >> 16) & 0x1f) + 0xffe8) + data->pitchToPlayer;
        object->rotation.heading = self->rotation.heading + spread;
        object->rotation.roll = 0;
        object->velocity.x = 0;
        object->velocity.y = 0;
        object->velocity.z = 5120;
        object->spawn.values.spawnValue = data->stats->attackDamage;
        object->spawn.values.spawnValue2 = 0;
    }
}
