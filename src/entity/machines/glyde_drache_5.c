#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800F2A60 */
uint8_t *GlydeDrache_FireStraightBulletAtPlayer(Model *self, int side, int maxAim)
{
    SceneObject *shot;
    EntityPosition *pos;
    int headingDelta;
    int pitchDelta;
    LongVector muzzle;
    EntityRotation angles;
    EntityPosition aimPoint;
    angles.pitch = self->rotation.pitch;
    angles.heading = self->rotation.heading;
    angles.roll = self->rotation.roll;
    muzzle = RotateVectorYXZ(&angles, (side != 0) ? 512 : -512, 3840, -2560);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        if (self->variant != 2) {
            shot->variant = 0x80;
        } else {
            shot->variant = 0x84;
        }
        shot->spawnFlags |= 2;
        pos = &shot->position.coordinates;
        pos->x.value = self->position.components.x.value + muzzle.x;
        shot->position.components.y.value = self->position.components.y.value + muzzle.y;
        shot->position.components.z.value = self->position.components.z.value + muzzle.z;
        aimPoint = g_playerEntity.position.coordinates;
        aimPoint.y.parts.units -= 64;
        headingDelta = GetHeadingTo(&g_playerEntity.position.coordinates, pos);
        headingDelta = ShortestAngleDelta12(self->rotation.heading, headingDelta);
        if (headingDelta > maxAim) {
            headingDelta = maxAim;
        }
        if (headingDelta < -maxAim) {
            headingDelta = -maxAim;
        }
        pitchDelta = ANGLE_180 - GetPitchTo(&aimPoint, pos);
        pitchDelta = ShortestAngleDelta12(self->rotation.pitch, pitchDelta);
        if (pitchDelta > maxAim) {
            pitchDelta = maxAim;
        }
        if (pitchDelta < -maxAim) {
            pitchDelta = -maxAim;
        }
        shot->rotation.pitch = pitchDelta + self->rotation.pitch;
        shot->rotation.heading = self->rotation.heading + headingDelta;
        shot->rotation.roll = self->rotation.roll;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityVariantStats[self->type][1].attackDamage;
    }
    return (uint8_t *)shot;
}
