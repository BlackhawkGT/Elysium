#include "angles.h"
#include "appo_and_dah.h"
#include "appo_and_dah_carried.h"
#include "appo_collision_flags.h"
#include "appo_front_of_base_motion.h"
#include "character_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "world_units.h"

/* 0x800ED584 */
uint32_t AppoAndDah_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    data->frontOfBaseData.calbania.moveEvents = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->frontOfBaseData.calbania.moveEvents |= APPO_AND_DAH_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->frontOfBaseData.calbania.moveEvents |= APPO_AND_DAH_CONTACT_WALL_Z;
        }
        if ((0 < self->velocity.y) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
            data->frontOfBaseData.calbania.moveEvents |= APPO_AND_DAH_CONTACT_FLOOR;
        }
        if ((data->frontOfBaseData.calbania.fallFlags & APPO_AND_DAH_BOUNCES) != 0) {
            ReflectAnglesOnCollision(&self->rotation, collision);
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->frontOfBaseData.calbania.moveEvents |= APPO_AND_DAH_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->frontOfBaseData.calbania.moveEvents |= APPO_AND_DAH_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight((EntityBody *)self);
    if ((signed char)self->airborne == 0) {
        if (((data->frontOfBaseData.calbania.fallFlags & APPO_AND_DAH_STICKS_TO_FLOOR) == 0) &&
            (16 < result - self->position.components.y.parts.units)) {
            data->frontOfBaseData.calbania.moveEvents |= APPO_AND_DAH_LEFT_FLOOR;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
    }
    return 0;
}

/* 0x800ED0E4 */
void AppoAndDah_FallAfterThrow(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Unit *dust;
    uint32_t landed;
    int i;
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);
    if ((APPO_AND_DAH_DATA(self)->hitData.hit.flags & HIT_BODY) != 0) {
        self->rotation.heading += ANGLE_180;
        data->frontOfBaseData.calbania.fallFlags |= APPO_AND_DAH_NO_HIT_SPHERE;
        AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                 self->position.components.y.parts.units - 64, self->position.components.z.parts.units);
        AdjustReputation(-500);
    }
    switch (self->phase) {
        case 0:
            landed = AppoAndDah_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->velocity.z = (uint16_t)self->velocity.z << 1;
                self->airborne = 0;
                self->acceleration.z = 32;
                self->velocity.y = 0;
                data->frontOfBaseData.calbania.fallFlags =
                    (data->frontOfBaseData.calbania.fallFlags | APPO_AND_DAH_STICKS_TO_FLOOR) & ~APPO_AND_DAH_BOUNCES;
                self->phase++;
                self->animation = 7;
                PlaySoundAt(SOUND_APPO_DAH_LAND, &self->position.coordinates);
            }
            break;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y,
                                  (int)self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (((g_frameCounter & 1) != 0) && (dust = CreateCommonUnit(), dust != 0)) {
                dust->flags = 1;
                dust->type = 0;
                dust->variant = 3;
                dust->spawnFlags |= 6;
                dust->position.x = self->position.components.x.parts.units;
                dust->position.y = self->position.components.y.parts.units;
                dust->position.z = self->position.components.z.parts.units;
                dust->spawn.values.spawnValue = 0x40;
            }
            if (0 <= self->velocity.z) {
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                self->phase++;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                for (i = 0; i < data->frontOfBaseData.calbania.pointCount; i++) {
                    if (data->routeData.route[i].x[self->variant] >
                        self->position.components.x.parts.units) {
                        data->frontOfBaseData.calbania.routePoint = (char)i;
                        break;
                    }
                }
                if (i == data->frontOfBaseData.calbania.pointCount) {
                    data->frontOfBaseData.calbania.routePoint = 8;
                }
                ENTITY_START_STATE(self, 1);
                data->frontOfBaseData.calbania.fallFlags &= ~APPO_AND_DAH_STICKS_TO_FLOOR;
            }
    }
    AppoAndDah_MoveWithCollision(self);
    if ((data->frontOfBaseData.calbania.moveEvents & (APPO_AND_DAH_CONTACT_WALL_X | APPO_AND_DAH_CONTACT_WALL_Z)) !=
            0 &&
        (signed char)self->airborne != 0) {
        if ((NEXT_RANDOM2() & 1) != 0) {
            self->rotation.heading += (NEXT_RANDOM2() & 0x1ff);
        } else {
            self->rotation.heading -= (NEXT_RANDOM2() & 0x1ff);
        }
        self->velocity.z >>= 1;
        self->velocity.y = -512;
        PlaySoundAt(SOUND_APPO_DAH_BUMP, &self->position.coordinates);
    }
}
