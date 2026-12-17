#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_position_words.h"
#include "random.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800F0318 */
void GlydeDrache_NinoRoof_FireWhileFlyingOut(Model *self)
{
    EntityPosition center;
    int centerHeading;
    int turnStep;
    uint32_t random;
    int orbit;
    uint8_t frameCount;
    short *forwardSpeed;
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    center.x.value = 0;
    center.z.value = 0;
    centerHeading = GetHeadingTo(&center, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->velocity.y = 0;
            random = NEXT_RANDOM2();
            orbit = -0x4000;
            if (random & 1) {
                orbit = 0x4000;
            }
            self->targetZData.orbitAngle = orbit;
            self->turnSpeed = 0;
            data->legTimer = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (GetDistanceXZ(&self->position.coordinates, &center) > 2816) {
                ENTITY_START_PHASE(self, 2);
            }
            frameCount = data->legTimer;
            if ((frameCount & 3) == 0) {
                if ((frameCount & 7) != 0) {
                    data->status |= 1;
                } else {
                    data->status |= 2;
                }
            }
            data->legTimer++;
            break;
        case 2:
            self->turnSpeed += 16;
            if (self->turnSpeed > 384) {
                self->turnSpeed = 384;
            }
            turnStep = self->turnSpeed >> 4;
            if ((uint32_t)(TurnEntityToward((struct EntityBody *)self,
                                            centerHeading + (self->targetZData.orbitAngle >> 4), turnStep) +
                           turnStep) < (uint32_t)(turnStep * 2)) {
                self->turnSpeed = 0;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    forwardSpeed = &self->velocity.z;
    if (ApproachMagnitude(forwardSpeed, -32, 1024) != 0) {
        *forwardSpeed = -1024;
    }
    MoveEntityLocal((void *)self, 0, self->velocity.y, *forwardSpeed);
}

/* 0x800F1B98 */
uint8_t *BonneDrache_FireStraightBulletAtPlayer(Model *self, int side, int maxAim)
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
    muzzle = RotateVectorYXZ(&angles, (side != 0) ? 1024 : -1024, 3712, -4992);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 9;
        if ((self->variant & 0xf) < 2) {
            shot->variant = 0;
        } else {
            shot->variant = 4;
        }
        shot->spawnFlags |= 2;
        pos = (EntityPosition *)&shot->position;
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
        shot->spawn.values.spawnValue2 = g_entityVariantStats[self->type][self->variant & 0xf].attackDamage;
    }
    return (uint8_t *)shot;
}
