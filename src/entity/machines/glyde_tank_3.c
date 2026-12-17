#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "random.h"
#include "tanks.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800EF80C */
uint8_t *GlydeTank_SpawnObjectFromPart(Actor *self, EntityBody *target, int pitchBias, int targetVisible)
{
    SceneObject *shot;
    short x;
    short y;
    int pitchSpread;
    int headingSpread;
    PaddedShortVector muzzle;
    PaddedShortVector muzzleSpot;
    switch ((GLYDE_TANK_DATA(self)->fireTimer >> 2) & 3) {
        case 0:
            x = 5;
            y = -20;
            pitchSpread = 10;
            headingSpread = -20;
            break;
        case 1:
            x = -20;
            y = -5;
            pitchSpread = -10;
            headingSpread = -20;
            break;
        case 2:
            x = -5;
            y = 20;
            pitchSpread = -10;
            headingSpread = 20;
            break;
        default:
            x = 20;
            y = 5;
            pitchSpread = 10;
            headingSpread = 20;
            break;
    }
    muzzleSpot.x = x;
    muzzleSpot.y = y - 90;
    muzzleSpot.z = -224;
    TransformPointByModelPart(self, 1, &muzzleSpot, &muzzle);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        shot->variant = 6;
        shot->spawnFlags |= 2;
        shot->position.components.x.parts.units = muzzle.x;
        shot->position.components.y.parts.units = muzzle.y;
        shot->position.components.z.parts.units = muzzle.z;
        if (targetVisible != 0) {
            shot->rotation.pitch = ANGLE_180 - GetPitchTo(&target->position.coordinates, &shot->position.coordinates) -
                                   pitchBias - (x << (NEXT_RANDOM2() & 1)) - pitchSpread;
            shot->rotation.heading =
                self->rotation.heading + self->moveHeading - (y << (NEXT_RANDOM2() & 1)) - headingSpread;
        } else {
            shot->rotation.pitch = ANGLE_180 - GetPitchTo(&target->position.coordinates, &shot->position.coordinates) -
                                   pitchBias - (x << (NEXT_RANDOM2() & 1));
            shot->rotation.heading = self->rotation.heading + self->moveHeading - (y >> (NEXT_RANDOM2() & 3));
        }
        shot->rotation.roll = 0;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityStats[self->type]->shotDamage;
    }
    return (uint8_t *)shot;
}
