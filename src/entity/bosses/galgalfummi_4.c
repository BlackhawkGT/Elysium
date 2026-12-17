#include "struct_copies.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "random.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800F4864 */
void Galgalfummi_LaunchStageObjectFromPart(Actor *self)
{
    SceneObject *object;
    uint32_t random;
    uint32_t turnRandom;
    uint32_t pitchRandom;
    int turn;
    int pitch;
    int speed;
    PaddedShortVector spawnPoint;
    PaddedShortVector point;
    object = CreateStageObject();
    if (object != 0) {
        point.x = 0;
        point.y = 32;
        point.z = -128;
        TransformPointByModelPart(self, 0, &point, &spawnPoint);
        turnRandom = NEXT_RANDOM_SEED2(g_randomSeed);
        pitchRandom = NEXT_RANDOM_SEED2(turnRandom);
        random = NEXT_RANDOM_SEED2(pitchRandom);
        g_randomSeed = random;
        turn = (turnRandom & 0x1ff) * 2 - 512;
        speed = ((random & 0xff0) >> 4) + 128;
        pitch = ((pitchRandom & 0x7fc0) >> 6) - 384;
        object->spawnFlags |= 2;
        object->flags = 1;
        object->type = 0x12;
        object->variant = 0;
        object->position.components.x.parts.units = spawnPoint.x;
        object->position.components.y.parts.units = spawnPoint.y;
        object->position.components.z.parts.units = spawnPoint.z;
        object->rotation.pitch = pitch;
        object->rotation.heading = self->rotation.heading + turn;
        object->rotation.roll = 0;
        object->velocity.x = 0;
        object->velocity.y = 0;
        object->velocity.z = -speed;
        object->acceleration.x = 0;
        object->acceleration.y = 0;
        object->acceleration.z = 0;
        object->spawn.owner = 0;
    }
}
