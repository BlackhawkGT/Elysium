#include "glyde_drache_variant3.h"
#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "entity_allocators.h"

/* 0x800F82A8 */
uint8_t *GlydeDrache_FireShotAtPlayer(Model *drache, int side, int maxAim)
{
    SceneObject *shot;
    EntityPosition *pos;
    int headingDelta;
    int pitchDelta;
    LongVector muzzle;
    EntityRotation angles;
    EntityPosition aimPoint;
    angles.pitch = drache->rotation.pitch;
    angles.heading = drache->rotation.heading;
    angles.roll = drache->rotation.roll;
    muzzle = RotateVectorYXZ(&angles, (side != 0) ? 512 : -512, 3840, -2560);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        if (drache->variant < 2) {
            shot->variant = 0x80;
        } else {
            shot->variant = 0x84;
        }
        shot->spawnFlags |= 2;
        pos = &shot->position.coordinates;
        pos->x.value = drache->position.components.x.value + muzzle.x;
        shot->position.components.y.value = drache->position.components.y.value + muzzle.y;
        shot->position.components.z.value = drache->position.components.z.value + muzzle.z;
        aimPoint = g_player.position.coordinates;
        aimPoint.y.parts.units -= 64;
        headingDelta = GetHeadingTo(&g_player.position.coordinates, pos);
        headingDelta = ShortestAngleDelta12(drache->rotation.heading, headingDelta);
        if (headingDelta > maxAim) {
            headingDelta = maxAim;
        }
        if (headingDelta < -maxAim) {
            headingDelta = -maxAim;
        }
        pitchDelta = ANGLE_180 - GetPitchTo(&aimPoint, pos);
        pitchDelta = ShortestAngleDelta12(drache->rotation.pitch, pitchDelta);
        if (pitchDelta > maxAim) {
            pitchDelta = maxAim;
        }
        if (pitchDelta < -maxAim) {
            pitchDelta = -maxAim;
        }
        shot->rotation.pitch = pitchDelta + drache->rotation.pitch;
        shot->rotation.heading = drache->rotation.heading + headingDelta;
        shot->rotation.roll = drache->rotation.roll;
        shot->spawn.values.spawnValue = 0x2d;
        shot->spawn.values.spawnValue2 = g_entityVariantStats[drache->type]->attackDamage;
    }
    return (uint8_t *)shot;
}
