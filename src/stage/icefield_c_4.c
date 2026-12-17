#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800F84AC */
void SpawnHorokkoWhenPlayerNear(SmallEntity *self)
{
    uint16_t spawnHeading;
    Actor *actor;
    int distanceXZ;
    EntityPosition position;
    position.x.value = (int)self->position.x << 16;
    position.y.value = (int)self->position.y << 16;
    position.z.value = (int)self->position.z << 16;
    distanceXZ = GetDistanceXZ(&position, &g_player.position.coordinates);
    if (distanceXZ <= 1024) {
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = 1;
            actor->type = 5;
            actor->spawnFlags |= SPAWN_STAGE_TYPE | 2;
            actor->subtype = 0;
            actor->variant = 2;
            actor->statsRow = 0;
            actor->spawn.settings.spawnSetting = self->variant;
            actor->previousRotation.pitch = 0;
            actor->rotation.pitch = 0;
            spawnHeading = self->extra.heading;
            actor->previousRotation.roll = 0;
            actor->previousRotation.heading = spawnHeading;
            actor->rotation.heading = spawnHeading;
            actor->rotation.roll = 0;
            actor->position.coordinates = position;
            PlaySoundAt(SOUND_RISE_FROM_GROUND, &actor->position.coordinates);
            RemoveSmallEntity(self);
        }
    }
}
