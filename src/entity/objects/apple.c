#include "angles.h"
#include "apple.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "models_misc.h"
#include "object_effect_records.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "collision_functions.h"


/* 0x800ED724 */
void UpdateApple(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapeCount = 2;
    }
    g_appleStates[self->state](self);
    self->spawn.settings.spawnSetting2 = 0;
    if (self->state != 2 && (self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 32, 256, 0);
    }
}

/* 0x800ED930 */
void Apple_FallAndBounce(Model *self)
{
    AppleData *data;
    uint32_t collision;
    int16_t center[3];
    int floorHeight;
    data = APPLE_DATA(self);
    if ((self->flags | ENTITY_ACTIVE) != 0) {
        if (data->hit.flags & HIT_BODY) {
            AllocateAuxRuntimeRecord(2, self->position.components.x.parts.units,
                                     self->position.components.y.parts.units, self->position.components.z.parts.units);
            ENTITY_START_STATE(self, 3);
            return;
        }
        self->velocity.y += 48;
        MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        collision = TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
        if ((int32_t)collision < 0) {
            collision = ResolveEntityMapCollision((struct EntityBody *)self, 2);
            self->mapCollision = collision;
            if ((int32_t)collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            if (ReflectAnglesOnCollision(&self->rotation, self->mapCollision) != 0) {
                if ((self->velocity.y < 0 ? -self->velocity.y : self->velocity.y) > 64) {
                    self->velocity.y = -self->velocity.y >> 1;
                    self->velocity.z >>= 1;
                    self->airborne = 1;
                    data->flags &= ~APPLE_THROWN;
                } else {
                    self->velocity.z = 0;
                    self->velocity.y = 0;
                    self->airborne = 0;
                }
            }
        }
        floorHeight = GetEntityFloorHeight((EntityBody *)self);
        if ((signed char)self->airborne == 0) {
            if (floorHeight - self->position.components.y.parts.units > 16) {
                self->airborne = 1;
            } else {
                self->position.components.y.value = floorHeight << 16;
            }
        }
        if (TryPlayerLiftEntity(self, 0) != 0) {
            ENTITY_START_STATE(self, 2);
            self->airborne = 0;
            self->flags |= ENTITY_VISIBLE;
            self->spawn.values.spawnValue2 = 256;
        }
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        if (data->flags & APPLE_THROWN) {
            center[0] = self->position.components.x.parts.units;
            center[1] = self->position.components.y.parts.units;
            center[2] = self->position.components.z.parts.units;
            AddHitSphere(center, &data->hit, ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | 0x20000c),
                         HIT_FROM_PLAYER | 1);
        } else {
            Apple_ClaimNearbyLinks(self);
        }
    }
    if (self->spawn.values.spawnValue2 < 40) {
        self->flags ^= ENTITY_VISIBLE;
    } else {
        self->flags |= ENTITY_VISIBLE;
    }
    self->spawn.values.spawnValue2--;
    if (self->spawn.values.spawnValue2 == 0) {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800ED7FC */
void Apple_Init(Model *self)
{
    if (AttachEntityModelDefault(self) == 0) {
        RemoveModel(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->scale.x = 640;
    self->scale.y = 640;
    self->scale.z = 640;
    self->collisionShape = &g_appleCollisionShape;
    self->rotation.pitch = 0;
    self->rotation.heading = NEXT_RANDOM2() & ANGLE_MASK;
    self->rotation.roll = 0;
    self->velocity.x = 0;
    self->extraCollisionShapes = g_appleExtraCollisionShapes;
    self->velocity.y = -256 - ((signed char)self->spawn.settings.spawnSetting2 - 8 + (NEXT_RANDOM2() % 16u)) * 32;
    self->velocity.z = 128 - ((signed char)self->spawn.settings.spawnSetting2 - 8 + (NEXT_RANDOM2() % 16u)) * 32;
    self->onEntity = 0;
    self->airborne = 1;
    *(uint16_t *)&self->spawn.values.spawnValue2 = 256;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EDBC4 */
void Apple_CarryUntilThrown(Model *self)
{
    uint32_t release;
    LongVector orientation;
    AppleData *data = APPLE_DATA(self);
    Player *player = &g_player;
    PlaceLiftedEntity((struct EntityBody *)self, 0, -14, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&orientation, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = orientation.y;
            self->velocity.z = orientation.z;
            data->flags |= APPLE_THROWN;
        } else {
            self->velocity.y = -512;
            self->velocity.x = 0;
            self->velocity.z = -256;
        }
        self->rotation.heading = player->rotation.heading;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->spawn.values.spawnValue2 = 256;
        ENTITY_START_STATE(self, 1);
        Apple_FallAndBounce(self);
    }
}

/* 0x800EDCD0 */
void Apple_ClaimNearbyLinks(Model *self)
{
    uint8_t *links;
    EntityHeader *linked;
    int currentDistance;
    int i;
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        links = &((EntityHeader *)GetEntityByHandle(self->spawn.settings.spawnSetting))->spawn.settings.spawnSetting;
        for (i = 0; i < 4; i++) {
            if (*links != 0) {
                linked = GetEntityByHandle(*links);
                if (linked->spawn.settings.spawnSetting != 0) {
                    if (linked->spawn.settings.spawnSetting != self->index) {
                        currentDistance = GetEntityDistance((struct EntityBody *)linked,
                                                            GetEntityByHandle(linked->spawn.settings.spawnSetting));
                        if (currentDistance >
                            GetEntityDistance((struct EntityBody *)linked, (struct EntityBody *)self)) {
                            linked->spawn.settings.spawnSetting = self->index;
                        }
                    }
                } else {
                    linked->spawn.settings.spawnSetting = self->index;
                }
            }
            links++;
        }
    }
}
