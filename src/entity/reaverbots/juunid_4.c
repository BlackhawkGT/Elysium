#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "juunid_work.h"
#include "player_struct.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800F2734 */
void Juunid_RollAtPlayer(Model *self)
{
    uint16_t distanceLeft;
    int turnLeft;
    int headingDelta;
    short turnAmount;
    uint32_t heading;
    JuunidMotionWork *motion = JUUNID_MOTION(self);
    switch (self->phase) {
        case 0:
            motion->behaviorFlags = 32;
            Juunid_SwapToModelVariant0(self);
            self->velocity.z = 0;
            PlaySoundAt(SOUND_JUUNID_TRANSFORM, &self->position.coordinates);
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            headingDelta = (self->moveHeading & ANGLE_MASK) - (heading & ANGLE_MASK);
            if (ANGLE_360 < headingDelta + 2048U) {
                headingDelta = (-headingDelta ^ 0xfffU) + 1;
            }
            if (headingDelta + 1024U < ANGLE_180) {
                turnAmount = (motion->pitchSpeed / 48) * 64;
                motion->acceleration.x = turnAmount;
                if (1024 < turnAmount) {
                    motion->acceleration.x = 1024;
                }
                motion->acceleration.x = (uint16_t)self->moveHeading + ANGLE_90 - (uint16_t)motion->acceleration.x;
                motion->behaviorFlags |= JUUNID_PLAYER_AHEAD;
            } else {
                motion->pitchSpeed = 2048 - motion->pitchSpeed;
                self->moveHeading = (self->moveHeading - ANGLE_180) & ANGLE_MASK;
                turnAmount = (motion->pitchSpeed / 48) * 64;
                motion->acceleration.x = turnAmount;
                if (1024 < turnAmount) {
                    motion->acceleration.x = 1024;
                }
                motion->acceleration.x = motion->acceleration.x - ANGLE_90 + self->moveHeading;
            }
            self->phase = 1;
            if (self->position.components.y.parts.units > self->spawn.values.spawnValue) {
                self->travelHeadingData.timer = -2;
            } else {
                self->travelHeadingData.timer = 2;
            }
        case 1:
            motion->acceleration.y = 4;
            self->position.components.y.parts.units += self->travelHeadingData.riseStep;
            if (self->travelHeadingData.riseStep > 0) {
                if (self->position.components.y.parts.units > self->spawn.values.spawnValue) {
                    self->position.components.y.parts.units = self->spawn.values.spawnValue;
                    --motion->acceleration.y;
                }
            } else if (self->position.components.y.parts.units < self->spawn.values.spawnValue) {
                self->position.components.y.parts.units = self->spawn.values.spawnValue;
                --motion->acceleration.y;
            }
            turnLeft = TurnEntityToward((EntityBody *)self, motion->acceleration.x, 64);
            if (turnLeft == 0) {
                --motion->acceleration.y;
            }
            if ((uint16_t)motion->acceleration.z < 320) {
                motion->acceleration.z += 8;
            } else {
                --motion->acceleration.y;
                motion->acceleration.z = 320;
            }
            if (motion->scaleOffset < 0) {
                motion->scaleOffset += 8;
            } else {
                --motion->acceleration.y;
                motion->scaleOffset = 0;
            }
            Juunid_UpdateScale(self);
            if (motion->acceleration.y == 0) {
                if ((self->rotation.heading & ANGLE_MASK) != (self->moveHeading & ANGLE_MASK)) {
                    motion->acceleration.x = motion->pitchSpeed / 48 + 1;
                    if (motion->behaviorFlags & JUUNID_PLAYER_AHEAD)
                        self->phase = 3;
                    else
                        self->phase = 4;
                } else {
                    self->phase = 2;
                }
                self->travelHeadingData.timer = 32;
                PlaySoundAt(SOUND_JUUNID_ROLL, &self->position.coordinates);
                motion->acceleration.y = 64;
            }
            break;
        case 2:
            if (motion->pitchSpeed <= 768) {
                if (motion->behaviorFlags & JUUNID_PLAYER_AHEAD)
                    self->phase = 3;
                else
                    self->phase = 4;
                motion->acceleration.x = 16;
            }
            break;
        case 3:
            self->rotation.heading += 64;
            --motion->acceleration.x;
            if (motion->acceleration.x == 0) {
                self->phase = 2;
                self->moveHeading = (self->moveHeading + ANGLE_90) & ANGLE_MASK;
                self->rotation.heading = self->moveHeading;
                motion->pitchSpeed = 2048;
            }
            break;
        case 4:
            self->rotation.heading -= 64;
            --motion->acceleration.x;
            if (motion->acceleration.x == 0) {
                self->phase = 2;
                self->moveHeading = (self->moveHeading - ANGLE_90) & ANGLE_MASK;
                self->rotation.heading = self->moveHeading;
                motion->pitchSpeed = 2048;
            }
            break;
        default:
            break;
    }
    if (self->velocity.x < 384) {
        self->velocity.x += self->travelHeadingData.timer;
    }
    self->rotation.roll -= self->velocity.x;
    if (self->phase > 1) {
        distanceLeft = motion->pitchSpeed;
        if (distanceLeft < 48) {
            self->velocity.z = -(distanceLeft << 4);
            motion->pitchSpeed = 0;
        } else {
            motion->pitchSpeed = distanceLeft - 48;
            self->velocity.z = -768;
        }
        MovePositionAtHeading(&self->position.coordinates, self->moveHeading, 0, 0, self->velocity.z);
        --motion->acceleration.y;
        if (motion->acceleration.y == 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}
