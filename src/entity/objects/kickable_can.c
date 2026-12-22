#include "angles.h"
#include "callbacks_entity.h"
#include "camera.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "kickable_can_states.h"
#include "message_ids.h"
#include "models_props.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "collision_angles.h"


/* 0x800EDBEC */
void KickableCan_Init(Model *self)
{
    PropData *data;
    if (self->variant == 1 && g_storyProgress < 2) {
        RemoveModel(self);
        return;
    }
    if (!AttachEntityModelDefault(self)) {
        RemoveModel(self);
        return;
    }
    data = PROP_DATA(self);
    ZeroWordRange(&self->rotation, &self->entityCollision);
    ZeroWordRange(data, &data->unitData.unit.unit);
    self->collisionShape = &g_kickableCanCollisionShape;
    self->extraCollisionShapes = g_kickableCanExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EDCA8 */
void KickableCan_BounceWhenKicked(Model *self)
{
    HeadingVector vector;
    EntityPosition *position = &self->position.coordinates;
    PropData *data = PROP_DATA(self);
    Player *player = &g_player;
    int value;
    int collision;
    uint32_t ySeed;
    uint32_t zSeed;
    uint32_t yBounce;
    uint32_t zBounce;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    value = GetHeadingTo(position, &player->position.coordinates);
    data->kickHeadingData.soundTimer = value;
    if ((short)value >= ANGLE_180) {
        data->kickHeadingData.soundTimer = value - ANGLE_360;
    }
    switch (self->step) {
        case 0:
            if (data->liftFlagsData.propFlags & 1) {
                PlaySoundAt(SOUND_KICKABLE_CAN_KICK, &self->position.coordinates);
                data->liftFlagsData.propFlags |= 2;
                data->riderHeightData.timer = 10;
                data->unitData.heading = player->rotation.heading;
                self->velocity.y = 640 - g_cameraState.lookPitch;
                (*(short *)&self->phase)++;
                self->velocity.z = 768;
                self->acceleration.y = -48;
                AdjustReputation(-16);
                self->step++;
            }
            break;
        case 1:
            if (--data->riderHeightData.timer == 0) {
                data->liftFlagsData.propFlags &= ~1;
                self->step = 0;
            }
            break;
    }
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MovePositionAtHeading(&self->position.coordinates, data->unitData.heading, 0, -self->velocity.y, -self->velocity.z);
    if (data->liftFlagsData.propFlags & 2) {
        self->rotation.pitch += 320;
        self->rotation.heading += 16;
        self->rotation.roll += 160;
        if (self->rotation.pitch >= ANGLE_180) {
            self->rotation.pitch -= ANGLE_360;
        }
        if (self->rotation.heading >= ANGLE_180) {
            self->rotation.heading -= ANGLE_360;
        }
        if (self->rotation.roll >= ANGLE_180) {
            self->rotation.roll -= ANGLE_360;
        }
    }
    if (self->position.components.x.parts.units >= -2096 && self->position.components.x.parts.units <= -2000 &&
        self->position.components.y.parts.units >= -128 && self->position.components.y.parts.units <= -96 &&
        self->position.components.z.parts.units >= -4048 && self->position.components.z.parts.units <= -4008) {
        PlaySoundAt(SOUND_KICKABLE_CAN_LAND, &self->position.coordinates);
        data->riderHeightData.timer = 15;
        self->flags &= ~ENTITY_VISIBLE;
        ENTITY_SET_STATE(self, 2);
        return;
    }
    if (self->position.components.x.parts.units >= 4144 && self->position.components.x.parts.units <= 4184 &&
        self->position.components.y.parts.units >= -128 && self->position.components.y.parts.units <= -96 &&
        self->position.components.z.parts.units >= 208 && self->position.components.z.parts.units <= 304) {
        PlaySoundAt(SOUND_KICKABLE_CAN_LAND, &self->position.coordinates);
        data->liftFlagsData.propFlags |= 4;
        data->riderHeightData.timer = 15;
        ENTITY_SET_STATE(self, 2);
        self->flags &= ~ENTITY_VISIBLE;
        return;
    }
    if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if (collision & COLLISION_WALL) {
            PlaySoundAt(SOUND_KICKABLE_CAN_HIT_WALL, &self->position.coordinates);
            vector.angles.pitch = 0;
            vector.angles.heading = data->unitData.heading;
            vector.angles.roll = 0;
            ReflectAnglesOnCollision(&vector.angles, collision);
            data->unitData.heading = vector.angles.heading;
        }
        if (collision & COLLISION_FLOOR) {
            ySeed = NEXT_RANDOM2();
            yBounce = (uint32_t)self->velocity.y * ((ySeed & 3) + 7);
            zSeed = NEXT_RANDOM2();
            zBounce = (uint32_t)self->velocity.z * ((zSeed & 3) + 7);
            self->velocity.y = -(yBounce >> 4);
            self->velocity.z = zBounce >> 4;
            if (self->velocity.y >= 0 ? self->velocity.y <= 32 : -self->velocity.y <= 32) {
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->acceleration.y = 0;
                if (data->liftFlagsData.propFlags & 2) {
                    data->liftFlagsData.propFlags &= ~2;
                    PlaySoundAt(SOUND_KICKABLE_CAN_LAND, &self->position.coordinates);
                    self->rotation.pitch = (self->rotation.pitch + ANGLE_45) & 0xfc00;
                    self->rotation.roll = (self->rotation.roll + ANGLE_45) & 0xfc00;
                    if (self->rotation.pitch >= ANGLE_180) {
                        self->rotation.pitch -= ANGLE_360;
                    }
                    if (self->rotation.pitch < -ANGLE_180) {
                        self->rotation.pitch += ANGLE_360;
                    }
                    if (self->rotation.roll >= ANGLE_180) {
                        self->rotation.roll -= ANGLE_360;
                    }
                    if (self->rotation.roll < -ANGLE_180) {
                        self->rotation.roll += ANGLE_360;
                    }
                }
            } else {
                PlaySoundAt(SOUND_KICKABLE_CAN_BOUNCE, &self->position.coordinates);
            }
        } else if (collision & COLLISION_CEILING) {
            PlaySoundAt(SOUND_KICKABLE_CAN_HIT_WALL, &self->position.coordinates);
            self->velocity.y = -self->velocity.y;
        }
    }
    if (data->liftFlagsData.propFlags & 2) {
        if (self->entityCollision != 0) {
            PlaySoundAt(SOUND_KICKABLE_CAN_HIT_WALL, &self->position.coordinates);
            if (self->entityCollision & (COLLISION_FLOOR | COLLISION_CEILING)) {
                self->entityCollision &= 0xf0ff;
            }
            vector.angles.pitch = 0;
            vector.angles.heading = data->unitData.heading;
            vector.angles.roll = 0;
            ReflectAnglesBySideFlags(&vector.angles, self->entityCollision);
            data->unitData.heading = vector.angles.heading;
        } else {
            QueueCollisionBody(self);
        }
    }
    self->entityCollision = 0;
    value = data->hit.flags;
    if (value & 0x80000) {
        data->liftFlagsData.propFlags |= 1;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    vector.point.x = self->position.components.x.parts.units;
    vector.point.y = self->position.components.y.parts.units;
    vector.point.z = self->position.components.z.parts.units;
    AddHitSphere(&vector.point.x, &data->hit, (self->index << 24) | (HIT_NO_LOCK_ON | 0x400008), HIT_BODY);
}

/* 0x800EE2C8 */
void KickableCan_ShowLandingMessage(Model *self)
{
    PropData *data = PROP_DATA(self);
    uint32_t message;
    if (data->riderHeightData.timer == 0) {
        if (GetMessageBoxStatus(4) == 0) {
            if (self->variant == 0) {
                if (!(data->liftFlagsData.propFlags & 4)) {
                    message = MESSAGE_YOSYONKE_CITY_CAN_PRIZE_200;
                } else {
                    message = MESSAGE_YOSYONKE_CITY_CAN_PRIZE_1000;
                }
            } else {
                if (!(data->liftFlagsData.propFlags & 4)) {
                    message = MESSAGE_YOSYONKE_CITY_CAN_PRIZE_5000;
                } else {
                    message = MESSAGE_YOSYONKE_CITY_CAN_PRIZE_1000;
                }
            }
            AdjustReputation(*(short *)&self->phase << 4);
            OpenMessageBox(4, DIALOGUE_TEXT_TABLE, message);
            RemoveModel(self);
        }
    } else {
        data->riderHeightData.timer--;
    }
}

/* 0x800EDB84 */
void UpdateKickableCan(Model *self)
{
    g_kickableCanStates[self->state](self);
    if (self->flags & ENTITY_VISIBLE) {
        AddShadow((struct EntityBody *)self, 32, 256, 0);
    }
}
