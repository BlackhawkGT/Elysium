#include "angles.h"
#include "callbacks_entity.h"
#include "character_attack_tables.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "johnny_defense_platform_data.h"
#include "johnny_defense_platform_dispatch.h"
#include "johnny_defense_platform_functions.h"
#include "johnny_defense_platform_paths.h"
#include "long_vector_views.h"
#include "model_part_transform_views.h"
#include "nino_gun_crewman.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "walk_routes.h"
#include "world_units.h"

void Johnny_DefensePlatform_DropLinkedModel(Actor *self, JohnnyDefensePlatformData *data);

/* 0x800F1020 */
uint32_t Johnny_DefensePlatform_MoveWithCollision(Actor *self)
{
    uint16_t floorHeight;
    uint32_t mapContact;
    int result;
    uint32_t collision;
    EntityRotation angles;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);

    collision = 0;
    data->contact = 0;
    mapContact = TestEntityMapCollision((EntityBody *)self);
    if ((mapContact & 0x20000000) != 0) {
        data->contact |= 8;
    }
    if ((int)mapContact < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 1;
        }
        if ((data->status & JOHNNY_DEFENSE_PLATFORM_BOUNCES) != 0) {
            angles.pitch = self->rotation.pitch;
            angles.heading = self->headPitchData.travelHeading;
            angles.roll = self->rotation.roll;
            result = ReflectAnglesOnCollision(&angles, collision);
            if (result != 0) {
                data->contact |= 2;
            }
            self->headPitchData.travelHeading = angles.heading;
            self->rotation.roll = angles.roll;
        }
    }
    if ((signed char)self->onEntity == 0) {
        if ((signed char)self->airborne == 0) {
            result = GetEntityFloorHeight((EntityBody *)self);
            if (result - self->position.components.y.parts.units > 32) {
                data->contact |= 4;
                return 1;
            }
            self->position.components.y.parts.units = result;
            return 0;
        }
        if ((data->status & JOHNNY_DEFENSE_PLATFORM_BOUNCES) == 0 &&
            (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            self->airborne = 0;
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
            data->contact |= 2;
        }
    }
    return 0;
}

/* 0x800EFE60 */
void Johnny_DefensePlatform_HoldWhileLifted(Actor *self)
{
    uint16_t playerHeading;
    uint32_t release;
    LongVectorHalves throwVelocity;
    Player *player = &g_player;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    if (self->phase == 0) {
        data->status = 8;
        NEXT_RANDOM2();
        data->frameCount = g_johnnyDefensePlatformCryIntervals[g_randomSeed & 0xf];
        self->animation = 3;
        ENTITY_START_PHASE(self, 1);
    }
    if (--data->frameCount == 0) {
        PlaySoundAt(SOUND_JOHNNY_LIFTED_CRY, 0);
        NEXT_RANDOM2();
        data->frameCount = g_johnnyDefensePlatformCryIntervals[g_randomSeed & 0xf];
    }
    PlaceLiftedEntity((EntityBody *)self, 0, 16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        PlaySoundAt(0x197, 0);
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity.vector, 0, -192, -768);
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.halves.y.low;
            self->velocity.z = throwVelocity.halves.z.low;
            data->status = 0xb;
        } else {
            self->velocity.y = -448;
            self->velocity.z = -256;
            data->status = 9;
        }
        self->acceleration.y = 64;
        playerHeading = player->rotation.heading;
        self->rotation.heading = player->rotation.heading;
        self->headPitchData.travelHeading = playerHeading;
        self->rotation.pitch = 0;
        self->airborne = 1;
        SetEntityPrevPositionToPlayer((EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Johnny_DefensePlatform_TumbleAndBounce(self);
    }
}

/* 0x800F0998 */
void Johnny_DefensePlatform_PlaceObjectBetweenParts(Actor *self, Model *object, const PaddedShortVector *localPoint,
                                                    short turn)
{
    PaddedShortVector handPoints[2];
    handPoints[0] = *localPoint;
    TransformPointByModelPart(self, 3, &handPoints[0], &handPoints[0]);
    handPoints[1] = *localPoint;
    TransformPointByModelPart(self, 5, &handPoints[1], &handPoints[1]);
    object->previousPosition = object->position.coordinates;
    *(EntityFacing *)&object->previousRotation = *(EntityFacing *)&object->rotation;
    object->position.components.x.parts.units = (handPoints[0].x + handPoints[1].x) >> 1;
    object->position.components.y.parts.units = (handPoints[0].y + handPoints[1].y) >> 1;
    object->position.components.z.parts.units = (handPoints[0].z + handPoints[1].z) >> 1;
    object->rotation.pitch = 0;
    object->rotation.heading = self->rotation.heading + turn;
}

/* 0x800F0394 */
SceneObject *Johnny_DefensePlatform_SpawnDamagingParticles(Actor *self)
{
    SceneObject *object;
    ShortVector point;

    object = CreateStageObject();
    if (object != 0) {
        object->flags = 1;
        object->type = 0x13;
        object->variant = 0;
        point.x = -60;
        point.y = -84;
        point.z = -48;
        TransformPointByModelPart(self, 0, &point, &point);
        object->position.components.x.parts.units = point.x;
        object->position.components.y.parts.units = point.y;
        object->position.components.z.parts.units = point.z;
        object->rotation.heading = self->rotation.heading;
    }
    return object;
}

/* 0x800EE454 */
uint32_t Johnny_DefensePlatform_StartPathToNearestPoint(Actor *self, JohnnyDefensePlatformData *data)
{
    int nearestPoint;
    nearestPoint = Johnny_DefensePlatform_FindNearestPoint(self);
    if (nearestPoint != 0) {
        Johnny_DefensePlatform_SetPathPoint(data, self->variant, nearestPoint);
        data->nextStep = 4;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return 1;
    }
    return 0;
}

/* 0x800F06B0 */
uint32_t Johnny_DefensePlatform_UpdateCollisionFlags(Actor *self)
{
    uint32_t collision;
    int reflected;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & COLLISION_WALL) != 0) {
            data->contact = 0x21;
        }
        if ((data->status & JOHNNY_DEFENSE_PLATFORM_BOUNCES) != 0) {
            reflected = ReflectAnglesOnCollision(&self->rotation, collision);
            if (reflected != 0) {
                data->contact |= 2;
            }
        }
    }
    if (self->onEntity != 0) {
        data->contact |= 0x10;
    }
    return 0;
}

/* 0x800F01B0 */
uint32_t Johnny_DefensePlatform_Bounce(Actor *self, uint32_t heading)
{
    if ((JOHNNY_DEFENSE_PLATFORM_DATA(self)->contact & 2) != 0) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z >>= 2;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += 64;
    return 0;
}

/* 0x800EE774 */
uint32_t Johnny_DefensePlatform_HeadToPlayerModel(Actor *self, JohnnyDefensePlatformData *data)
{
    uint32_t modelHandle;
    Model *model;
    modelHandle = Johnny_DefensePlatform_FindCrateToCarry(self);
    if (modelHandle != 0) {
        model = &g_models[modelHandle - MODEL_FIRST_INDEX];
        data->goalX = model->position.components.x.parts.units;
        data->goalZ = model->position.components.z.parts.units;
        data->target = modelHandle;
        data->nextStep = 6;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    return modelHandle;
}

/* 0x800EFC44 */
void Johnny_DefensePlatform_GetUp(Actor *self)
{
    if (self->phase == 0) {
        self->animation = 9;
        ENTITY_START_PHASE(self, 1);
        return;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        if (self->life >= 0) {
            self->step = 0;
        } else {
            self->step = 11;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF068 */
int Johnny_DefensePlatform_HeadToFixedPoint(Actor *self, JohnnyDefensePlatformData *data)
{
    if (Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(self, data) != 0) {
        data->goalX = 1384;
        data->goalZ = 1680;
        data->nextStep = 5;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        return 1;
    }
    return 0;
}

/* 0x800F03B4 */
void Johnny_DefensePlatform_KnockedDown(Actor *self)
{
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    int result;
    if ((data->contact & 1) != 0) {
        self->acceleration.z = 0;
        self->velocity.z = 0;
    }
    switch (self->phase) {
        case 0:
            Johnny_DefensePlatform_DropLinkedModel(self, data);
            data->status = 0x1d;
            result = ShortestAngleDelta12(self->rotation.heading, data->secondHitData.secondHitHeading);
            self->animation = 8;
            self->velocity.z = 384;
            self->acceleration.z = -16;
            if ((data->hit.flags & HIT_HEAVY) != 0) {
                self->velocity.y = -384;
            } else {
                self->velocity.y = -192;
            }
            if (self->life < 0 && data->smoking == 0) {
                self->velocity.y = -768;
                self->velocity.z = 256;
                data->frameCount = 0;
                data->offScreenTimer = 30;
                PlaySoundAt(SOUND_JOHNNY_KNOCKED_OUT, &self->position.coordinates);
            } else {
                PlaySoundAt(0x197, &self->position.coordinates);
            }
            if (result + 1024U < 2048 && (data->secondHitData.secondHit & 0xffff0000) != 0) {
                self->animation = 10;
                self->velocity.z = -self->velocity.z;
                self->acceleration.z = -self->acceleration.z;
            }
            self->acceleration.y = 64;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            result = Johnny_DefensePlatform_Bounce(self, self->rotation.heading);
            if (result != 0) {
                self->velocity.z = (uint16_t)self->velocity.z * 2;
                self->airborne = 0;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            if ((data->contact & 4) != 0) {
                self->airborne = 1;
                ENTITY_START_PHASE(self, 1);
            } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->airborne = 0;
                if (self->life < 0) {
                    data->smoking = 1;
                }
                self->spawn.settings.spawnSetting4 = 0;
                self->step = 10;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if (self->life < 0 && data->smoking == 0 && (data->frameCount & 3) == 0) {
        NinoGunCrewman_SpawnRisingSmoke(self, 0, 8);
    }
    data->frameCount++;
    if ((self->animationEvents & 1) != 0) {
        self->velocity.z += self->acceleration.z;
        if ((short)(self->velocity.z ^ self->acceleration.z) >= 0) {
            self->velocity.z = 0;
        }
    }
}

/* 0x800F030C */
void Johnny_DefensePlatform_FallToGround(Actor *self)
{
    int landed;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    switch (self->phase) {
        case 0:
            *(volatile uint8_t *)&self->animation = 13;
            data->status = 9;
            self->acceleration.y = 64;
            self->velocity.y = 0;
            self->airborne = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            landed = Johnny_DefensePlatform_Bounce(self, self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                if (self->life >= 0) {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 11;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F0F5C */
void Johnny_DefensePlatform_TurnDamagingParticles(int objectHandle, int heading)
{
    SceneObject *object;
    if (objectHandle != 0) {
        object = &g_objects[objectHandle - OBJECT_FIRST_INDEX];
        if ((object->flags & ENTITY_ACTIVE) != 0 && object->type == 0x13) {
            object->rotation.heading = heading;
        }
    }
}

/* 0x800F06D8 */
void Johnny_DefensePlatform_LandAfterThrow(Actor *self)
{
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->rotation.pitch = 0;
        if (self->animation != 8) {
            self->animation = 10;
            data->animationFrame = 10;
        }
        ENTITY_START_PHASE(self, 1);
    } else if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 10;
        ENTITY_RESET_PHASE(self);
    }
    MovePositionAtHeading(&self->position.coordinates, self->headPitchData.travelHeading, 0, 0, self->velocity.z);
}

/* 0x80104CF0, 0x80105840 */
int g_johnnyDefensePlatformCryIntervals[16] = {
    45, 30, 60, 90, 30, 60, 90, 60, 60, 30, 60, 90, 30, 45, 90, 60,
};

/* 0x800EE708 */
void UpdateJohnny_DefensePlatform(Actor *self)
{
    JohnnyDefensePlatformData *data;
    EntityStats *stats;
    int hitOptions;
    int distanceToPlayer;
    short hitCenter[4];
    uint16_t *sharedAngles;
    int recordsAttacker;
    data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    *(EntityFacing *)&self->previousRotation = *(EntityFacing *)&self->rotation;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->life >= 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = 0x190c;
    }
    g_johnnyDefensePlatformStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    distanceToPlayer = GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates);
    if ((data->contact & 8) &&
        (distanceToPlayer > g_drawDistance * 4 || IsOffScreenAndFar(&self->position.coordinates, 0) != 0)) {
        Johnny_DefensePlatform_LowerReputation(self);
        RemoveActor(self);
        return;
    }
    if (self->position.components.y.parts.units > g_drawDistance * 2) {
        Johnny_DefensePlatform_LowerReputation(self);
        RemoveActor(self);
        return;
    }
    if (self->life < 0) {
        if (IsOffScreenAndFar(&self->position.coordinates, 512) != 0) {
            if (--data->offScreenTimer == 0) {
                Johnny_DefensePlatform_LowerReputation(self);
                RemoveActor(self);
                return;
            }
        } else {
            data->offScreenTimer = 30;
        }
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        data->animationFrame = 0;
    }
    sharedAngles = *g_sharedWorkHalves;
    sharedAngles[1] += self->moveHeading;
    SetOriginalStackRootTransformCaller(0x1F8003B8, ORIGINAL_EVENT_SCENE_ADDRESS, 0); /* original stack */
    UpdateAnimationRootTransform(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    stats = g_entityStats[self->type];
    hitOptions = data->status;
    hitCenter[0] = self->position.components.x.parts.units;
    hitCenter[1] = self->position.components.y.parts.units - 100;
    hitCenter[2] = self->position.components.z.parts.units;
    if ((hitOptions & JOHNNY_DEFENSE_PLATFORM_NO_HIT_SPHERE) == 0) {
        if ((hitOptions & 2) == 0) {
            recordsAttacker = hitOptions & 0x20;
            recordsAttacker = (recordsAttacker != 0) << 20;
            AddHitSphere(hitCenter, &data->hit,
                         ((uint32_t)self->index << 24) |
                             ((recordsAttacker | HIT_NO_LOCK_ON | HIT_CLASS_OBJECT) & 0xff0000u) |
                             HIT_RECORD_ATTACKER_DIRECTION | 0x12,
                         HIT_NO_DANGER_WARNING | HIT_BODY);
        } else {
            AddHitSphere(hitCenter, &data->hit,
                         ((uint32_t)self->index << 24) | (HIT_RECORD_ATTACKER_DIRECTION | 0x200012),
                         stats->contactDamage | HIT_FROM_PLAYER);
        }
    }
    if (*(uint16_t *)&self->state != 2) {
        WriteOriginalStackBeforeShadow(self, 64, 256, 0, 40); /* original stack */
        AddShadow((EntityBody *)self, 64, 256, 0);
        if ((hitOptions & JOHNNY_DEFENSE_PLATFORM_CARRYING) == 0) {
            QueueCollisionProbe(self, 0, -1, 0);
        }
    }
    if ((hitOptions & JOHNNY_DEFENSE_PLATFORM_CARRYING) == 0) {
        QueueCollisionBody(self);
    }
}

/* 0x800EF31C */
int Johnny_DefensePlatform_IsTargetCrateUnavailable(Actor *self, JohnnyDefensePlatformData *data)
{
    uint32_t groupModels[4];
    unsigned int count;
    DefensePlatformBSpawnerData *group;
    Model *model;
    uint16_t *ids;
    int value;
    unsigned int i;
    uint32_t modelKey;
    Player *player = &g_player;
    count = 0;
    group = &(
        (DefensePlatformBSpawnerData *)g_smallEntities)[self->spawn.settings.spawnSetting3 - SMALL_ENTITY_FIRST_INDEX];
    if (group->object.flags & ENTITY_ACTIVE) {
        ids = group->models.crates.modelIds;
        i = 3;
        do {
            value = *ids++;
            if (value != 0) {
                model = &g_models[value - MODEL_FIRST_INDEX];
                if (model->onEntity != 0) {
                    groupModels[count++] = (uintptr_t)model->groundEntity & 0x1fffff;
                }
            }
        } while (i-- > 0);
    }
    model = &g_models[data->target - MODEL_FIRST_INDEX];
    modelKey = (uintptr_t)model & 0x1fffff;
    if ((model->flags & ENTITY_ACTIVE) && (uint16_t)model->spawn.values.spawnValue == 0) {
        if (player->onEntity != 0 && ((uintptr_t)player->groundEntity & 0x1fffff) == modelKey) {
            return 0;
        }
        value = (model->position.components.y.value - self->position.components.y.value) >> 16;
        if ((uint32_t)(value + 16) < 32) {
            while (count-- > 0) {
                if (groupModels[count] == modelKey) {
                    return -1;
                }
            }
            return 0;
        }
    }
    return -1;
}

/* 0x800EF4A0 */
uint32_t Johnny_DefensePlatform_CheckPlayerInFront(Actor *self)
{
    Player *player = &g_player;
    int angleToPlayer;
    int distanceToPlayer;
    uint32_t headingToPlayer;
    distanceToPlayer = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if (distanceToPlayer < 128) {
        headingToPlayer = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
        angleToPlayer = ShortestAngleDelta12(self->rotation.heading, headingToPlayer);
        if (angleToPlayer + 1024U <= ANGLE_180) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return 1;
        }
    }
    return 0;
}

/* 0x800EF7AC */
void Johnny_DefensePlatform_TurnFromWall(Actor *self)
{
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    int value;
    uint32_t heading;
    EntityPosition aheadPoint;

    if (self->phase == 0) {
        value = self->entityCollision;
        if (value == 0) {
            value = self->mapCollision;
            aheadPoint.z.value = 0;
            aheadPoint.x.value = 0;
            if ((value & 0x100) != 0) {
                aheadPoint.x.value = -0x1000000;
            }
            if ((value & 0x200) != 0) {
                aheadPoint.x.value = 0x1000000;
            }
            if ((value & 0x400) != 0) {
                aheadPoint.z.value = -0x1000000;
            }
            if ((value & 0x800) != 0) {
                aheadPoint.z.value = 0x1000000;
            }
        } else {
            aheadPoint.z.value = *(rcossin_tbl + (self->rotation.heading & ANGLE_MASK) * 2 + 1) << 12;
            aheadPoint.x.value = *(rcossin_tbl + (self->rotation.heading & ANGLE_MASK) * 2) << 12;
        }
        aheadPoint.x.value += self->position.components.x.value;
        aheadPoint.z.value += self->position.components.z.value;
        heading = GetHeadingTo(&aheadPoint, &self->position.coordinates);
        value = ShortestAngleDelta12(self->rotation.heading, heading);
        if ((data->status & 0x20) == 0) {
            data->status = 0;
            self->turnSpeed = value < 0 ? -32 : 32;
        } else {
            data->status = 0x20;
            self->turnSpeed = value < 0 ? -64 : 64;
        }
        ENTITY_START_PHASE(self, 1);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    self->rotation.heading += self->turnSpeed;
    if ((data->contact & 1) == 0) {
        if (self->life >= 0) {
            self->step = data->status >> 5 & 1;
        } else {
            self->step = 11;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0040 */
void Johnny_DefensePlatform_TumbleAndBounce(Actor *self)
{
    EntityStats *stats;
    uint32_t landed;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    stats = g_entityStats[self->type];
    if (self->phase == 0) {
        self->rotation.pitch += 64;
        if (self->rotation.pitch > ANGLE_45) {
            self->rotation.pitch = ANGLE_45;
        }
        if ((data->contact & 1) != 0) {
            self->animation = 8;
            data->animationFrame = 16;
            self->velocity.z >>= 1;
            self->rotation.pitch = 0;
            ENTITY_START_PHASE(self, 1);
        }
    }
    if ((data->hit.flags & HIT_BODY) != 0 && self->animation != 8) {
        self->animation = 8;
        data->animationFrame = 16;
        self->velocity.z >>= 1;
        self->headPitchData.travelHeading += ANGLE_180;
        self->rotation.pitch = 0;
        data->status |= JOHNNY_DEFENSE_PLATFORM_NO_HIT_SPHERE;
        ENTITY_START_PHASE(self, 1);
        if (self->life >= 0) {
            if (AddEntityLife(self, -stats->attackDamage) != 0) {
                NinoGunCrewman_SpawnRisingSmoke(self, 0, 0);
                data->smoking = 1;
            }
        }
    }
    landed = Johnny_DefensePlatform_Bounce(self, self->headPitchData.travelHeading);
    if (landed != 0) {
        self->airborne = 0;
        ENTITY_START_STATE(self, 0x901);
    }
    Johnny_DefensePlatform_MoveWithCollision(self);
}

/* 0x800EFCA0 */
void Johnny_DefensePlatform_RunAroundSmoking(Actor *self)
{
    uint32_t random;
    int headingToPlayer;
    int turnSpeed;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -320;
            self->headTurnData.running = 1;
            data->status = 0;
            random = NEXT_RANDOM2();
            turnSpeed = ((uint8_t)(0xaaaaaaaa >> (random & 0x1f)) & 1) ? 1536 : -1536;
            self->turnSpeed = turnSpeed;
            ENTITY_START_PHASE(self, 1);
        case 1:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityTowardNoSnap((EntityBody *)self, headingToPlayer + self->turnSpeed, 64);
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    if ((data->contact & 1) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->target & 7) == 0) {
        random = NEXT_RANDOM2();
        if ((int32_t)(0x15c200u << (random & 0x1f)) < 0) {
            NinoGunCrewman_SpawnRisingSmoke(self, -140, 8);
        }
    }
    data->target++;
}

/* 0x800F0490 */
Model *Johnny_DefensePlatform_GetLinkedModel(Actor *self)
{
    SmallEntity *unit;
    Model *model;

    unit = g_smallEntities + (self->spawn.settings.spawnSetting3 - SMALL_ENTITY_FIRST_INDEX);
    if (unit->flags & ENTITY_ACTIVE) {
        model = &g_models[*(signed char *)&unit->spawn.settings.spawnSetting - MODEL_FIRST_INDEX];
        if (model->flags & ENTITY_ACTIVE)
            return model;
    }
    return 0;
}

/* 0x800EE4B8 */
int Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(Actor *self, JohnnyDefensePlatformData *unusedData)
{
    Model *linkedModel = Johnny_DefensePlatform_GetLinkedModel(self);
    SmallEntity *group = &g_smallEntities[self->spawn.settings.spawnSetting3 - SMALL_ENTITY_FIRST_INDEX];
    if (linkedModel != 0 && *(signed char *)&group->spawn.settings.spawnSetting4 != 0 &&
        GetDistanceXZ(&g_player.position.coordinates, &linkedModel->position.coordinates) > 512 &&
        (linkedModel->flags & ENTITY_ACTIVE) != 0 && *(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 0) {
        return 1;
    }
    return 0;
}

/* 0x800EE410 */
void Johnny_DefensePlatform_SetPathPoint(JohnnyDefensePlatformData *data, int variant, int pointNumber)
{
    int16_t *point;
    JohnnyDefensePlatformPath *path;
    pointNumber--;
    path = &g_johnnyDefensePlatformPaths[variant];
    data->target = pointNumber;
    point = path->targets[pointNumber];
    data->goalX = point[0];
    data->goalZ = point[1];
}

/* 0x800EEA18 */
void Johnny_DefensePlatform_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    Model *linkedModel;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->moveHeading = 0;
    self->collisionShape = &g_johnnyDefensePlatformCollisionShape;
    self->extraCollisionShapes = g_johnnyDefensePlatformExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    self->headTurnData.running = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    if (self->variant != 0) {
        linkedModel = Johnny_DefensePlatform_GetLinkedModel(self);
        if (linkedModel != 0) {
            linkedModel->spawn.settings.spawnSetting3 = self->index;
        }
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x80104C1C */
CollisionShape g_johnnyDefensePlatformCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x800F0D50 */
int Johnny_DefensePlatform_FindNearestPoint(Actor *self)
{
    JohnnyDefensePlatformPath *path;
    int i;
    int mask;
    int distance;
    int nearestDistance;
    int nearest;
    path = &g_johnnyDefensePlatformPaths[self->variant];
    nearestDistance = 0x7fffffff;
    nearest = 0;
    i = path->count;
    mask = 0x10 << (i - 1);
    for (; i != 0; i--) {
        if (((signed char)self->spawn.settings.spawnSetting & mask) != 0) {
            distance = GetDistanceXZ(&self->position.coordinates, &path->points[i - 1]);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = i;
            }
        }
        mask = (unsigned)mask >> 1;
    }
    if (nearest != 0) {
        return nearest;
    }
    nearestDistance = 0x7fffffff;
    i = path->count;
    mask = 1 << (i - 1);
    for (; i != 0; i--) {
        if (((signed char)self->spawn.settings.spawnSetting & mask) != 0) {
            distance = GetDistanceXZ(&self->position.coordinates, &path->points[i - 1]);
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = i;
            }
        }
        mask = (unsigned)mask >> 1;
    }
    return nearest;
}

/* 0x800EF0CC */
uint32_t Johnny_DefensePlatform_FindCrateToCarry(Actor *self)
{
    DefensePlatformBSpawnerData *group;
    Player *player = &g_player;
    Model *model;
    uint16_t *ids;
    uint32_t id;
    uint32_t modelKey;
    int x;
    int coordinate;
    unsigned int modelCount;
    unsigned int i;
    uint32_t groupModels[4];

    group = &(
        (DefensePlatformBSpawnerData *)g_smallEntities)[self->spawn.settings.spawnSetting3 - SMALL_ENTITY_FIRST_INDEX];
    if ((group->object.flags & ENTITY_ACTIVE) != 0) {
        modelCount = 0;
        ids = group->models.crates.modelIds;
        i = 3;
        do {
            id = *ids++;
            if (id != 0) {
                model = &g_models[id - MODEL_FIRST_INDEX];
                if ((signed char)model->onEntity != 0) {
                    groupModels[modelCount++] = (uintptr_t)model->groundEntity & 0x1fffff;
                }
            }
        } while (i-- > 0);
        i = group->models.crates.modelIds[g_frameCounter % 4];
        if (i != 0) {
            model = &g_models[i - MODEL_FIRST_INDEX];
            modelKey = (uintptr_t)model & 0x1fffff;
            if ((model->flags & ENTITY_ACTIVE) != 0 && (uint16_t)model->spawn.values.spawnValue == 0 &&
                ((signed char)player->onEntity == 0 || ((uintptr_t)player->groundEntity & 0x1fffff) != modelKey)) {
                coordinate = (model->position.components.y.value - self->position.components.y.value) >> 16;
                if ((uint32_t)(coordinate + 16) < 32) {
                    x = model->position.components.x.parts.units;
                    coordinate = model->position.components.z.parts.units;
                    if (x < 1280 || (uint32_t)coordinate > 1024) {
                        while (modelCount-- > 0) {
                            if (groupModels[modelCount] == modelKey) {
                                return 0;
                            }
                        }
                        return i;
                    }
                }
            }
        }
    }
    return 0;
}

/* 0x800EFB3C */
void Johnny_DefensePlatform_DropLinkedModel(Actor *self, JohnnyDefensePlatformData *data)
{
    Model *model;
    if ((data->status & JOHNNY_DEFENSE_PLATFORM_CARRYING) != 0) {
        model = &g_models[data->target - MODEL_FIRST_INDEX];
        if ((model->flags & ENTITY_ACTIVE) != 0 && (signed char)model->spawn.settings.spawnSetting2 == 0) {
            model->spawn.settings.spawnSetting = 2;
            model->velocity.y = -512;
            model->velocity.z = -256;
        }
    }
}

/* 0x800EFE20 */
void Johnny_DefensePlatform_CarriedOrThrown(Actor *self)
{
    if (self->step == 0) {
        Johnny_DefensePlatform_HoldWhileLifted(self);
        return;
    }
    Johnny_DefensePlatform_TumbleAndBounce(self);
}

/* 0x800F0750 */
int Johnny_DefensePlatform_TakeDamage(Actor *self)
{
    uint32_t hit;
    EntityStats *stats;
    int32_t damage;
    int hitResult;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    hitResult = 0;
    stats = g_entityStats[self->type];
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if ((data->status & JOHNNY_DEFENSE_PLATFORM_IGNORES_HITS) != 0) {
        return 0;
    }
    if ((damage != 0 && (hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_ATTACK)) != 0) || (hit & 0x6080000) != 0) {
        self->spawn.settings.spawnSetting4 = (char)(hit >> 16);
        if (data->waitTimer + damage >= 16 || (hit & 0x6120000) != 0) {
            hitResult = 1;
            data->waitTimer = 0;
        } else {
            data->waitTimer += damage;
        }
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_FROM_PLAYER) != 0 && hitResult != 0) {
            if ((hit & HIT_HEAVY) == 0) {
                AdjustReputation(-(uint32_t)stats->hitRadiusData.hitReputationCost);
            } else {
                AdjustReputation(-(uint32_t)stats->reputationCost);
                hitResult = 1;
                data->waitTimer = 0;
            }
        }
        if (AddEntityLife(self, -damage) != 0) {
            hitResult = 2;
        }
    }
    return hitResult;
}

/* 0x800F1444 (ST15T), 0x800F0924 (ST16T) */
void Johnny_DefensePlatform_LowerReputation(Actor *self)
{
    SmallEntity *smallEntity;
    int hit = (signed char)self->spawn.settings.spawnSetting4 << 16;
    if (self->state == 2) {
        /* AdjustReputation never reads the second argument, the saved hit flags. */
        ((int (*)())AdjustReputation)(-10000, hit);
        smallEntity = CreateSmallEntity();
        if (smallEntity != 0) {
            smallEntity->flags = 1;
            smallEntity->type = 0x1b;
            smallEntity->variant = 0;
            smallEntity->spawn.values.spawnValue = 0x16;
            smallEntity->spawn.settings.spawnSetting3 = 0x7f;
            smallEntity->extra.gameFlag = -1;
        }
    }
}

/* 0x800EF980 */
void Johnny_DefensePlatform_StandWhilePlayerNear(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    JohnnyDefensePlatformData *data;
    int angleToPlayer;
    int distanceXZ;
    uint32_t value;
    Player *player;

    data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    player = &g_player;
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 0;
            value = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12(self->rotation.heading, value);
            self->turnSpeed = ((angleToPlayer <= 0) - 1 & -64) + 32;
            data->frameCount = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            distanceXZ = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
            value = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            angleToPlayer = ShortestAngleDelta12(self->rotation.heading, value);
            value = distanceXZ + 256;
            if (value > 512 || (uint32_t)(angleToPlayer + 1152) > 2304) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            break;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
    }
    if (self->variant != 0 && Johnny_DefensePlatform_HeadToFixedPoint(self, data) == 0) {
        Johnny_DefensePlatform_HeadToPlayerModel(self, data);
    }
}

/* 0x800EEC4C */
void Johnny_DefensePlatform_WalkRoute(Actor *self)
{
    JohnnyDefensePlatformData *data;
    WalkRoutePoint *point;
    int linkCount;
    unsigned i;
    int nextPoint;
    int targetHeading;
    EntityPosition waypoint;

    data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 1;
            self->velocity.z = -128;
            if (self->headTurnData.running != 0) {
                self->animation = 2;
                self->velocity.z = -320;
                data->status |= 0x20;
            }
            point = &g_stageWalkRoutes[0][(signed char)data->routePoint];
            data->goalX = point->x;
            data->goalZ = point->z;
            ENTITY_START_PHASE(self, 1);
        case 1:
            /* The waypoint's height is never set. */
            waypoint.x.value = (uint32_t)data->goalX << 16;
            waypoint.z.value = (uint32_t)data->goalZ << 16;
            targetHeading = GetHeadingTo(&waypoint, &self->position.coordinates);
            TurnEntityTowardNoSnap((EntityBody *)self, targetHeading, 32);
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            i = waypoint.x.parts.units - self->position.components.x.parts.units;
            if (i + 128 < 256) {
                i = waypoint.z.parts.units - self->position.components.z.parts.units;
                if (i + 128 < 256) {
                    ENTITY_START_PHASE(self, 2);
                }
            }
            break;
        case 2:
            point = &g_stageWalkRoutes[0][(signed char)data->routePoint];
            linkCount = 0;
            i = 3;
            do {
                linkCount += ((uint8_t)point->next[i] ^ 0x80) >> 7;
            } while (i-- > 0);
            if (linkCount <= 1) {
                nextPoint = point->next[0];
            } else {
                i = (uint16_t)NEXT_RANDOM2() % linkCount;
                if (point->next[i] == (signed char)data->previousRoutePoint) {
                    i = (int)(i + 1) % linkCount;
                }
                nextPoint = point->next[i];
            }
            data->previousRoutePoint = data->routePoint;
            data->routePoint = nextPoint;
            ENTITY_RESET_PHASE(self);
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            break;
    }
    if ((data->contact & 1) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    Johnny_DefensePlatform_CheckPlayerInFront(self);
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
    }
    if (self->variant != 0 && Johnny_DefensePlatform_HeadToPlayerModel(self, data) == 0) {
        Johnny_DefensePlatform_HeadToFixedPoint(self, data);
    }
}

/* 0x800EEB14 */
void Johnny_DefensePlatform_RunStep(Actor *self)
{
    int result;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    if (self->entityCollision != 0) {
        Johnny_DefensePlatform_UpdateCollisionFlags(self);
    }
    if ((((signed char)self->wasOnEntity != 0) && ((signed char)self->onEntity == 0)) &&
        ((JOHNNY_DEFENSE_PLATFORM_DATA(self)->status & 8) == 0)) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
    result = Johnny_DefensePlatform_TakeDamage(self);
    if (result != 0) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
    g_johnnyDefensePlatformSteps[self->step](self);
    result = Johnny_DefensePlatform_MoveWithCollision(self);
    if ((result != 0) && ((data->status & 8) == 0)) {
        self->step = 7;
        ENTITY_RESET_PHASE(self);
    }
    if ((data->status & JOHNNY_DEFENSE_PLATFORM_CARRYING) == 0) {
        result = TryPlayerLiftEntity(self, 0);
        if (result != 0) {
            ENTITY_START_STATE(self, 2);
        }
    }
    if (((g_frameCounter & 1) != 0) && (data->waitTimer != 0)) {
        data->waitTimer--;
    }
}

/* 0x800EF530 */
void Johnny_DefensePlatform_RunToGoal(Actor *self)
{
    EntityPosition *position;
    uint8_t nextStep;
    EntityPosition *routePoint;
    JohnnyDefensePlatformPath *path;
    Model *model;
    int angle;
    int distance;
    EntityPosition goal = {0}; /* original stack */
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);

    goal.x.parts.units = data->goalX;
    goal.z.parts.units = data->goalZ;
    ReadDefensePlatformFractions(&goal, 0x1F800370); /* original stack */
    position = &self->position.coordinates;
    angle = GetHeadingTo(&goal, position);
    if (self->phase == 0) {
        self->animation = 2;
        data->status = 0x20;
        self->velocity.z = -320;
        self->headTurnData.running = 1;
        ENTITY_START_PHASE(self, 1);
    }
    angle = TurnEntityToward((EntityBody *)self, angle, 64);
    if (angle + 512U <= 1024) {
        MoveEntityLocal((EntityBody *)self, 0, 0, -320);
    }
    if ((data->contact & 1) != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    distance = GetDistanceXZ(position, &goal);
    if (distance <= 32) {
        self->step = data->nextStep;
        ENTITY_RESET_PHASE(self);
    }
    nextStep = data->nextStep;
    switch (nextStep) {
        case 4:
            path = &g_johnnyDefensePlatformPaths[self->variant];
            routePoint = &path->points[data->target];
            distance = GetDistanceXZ(position, routePoint);
            if (distance < 512) {
                self->step = data->nextStep;
                ENTITY_RESET_PHASE(self);
            }
            if (angle + 256U >= 512) {
                return;
            }
            if ((*(signed char *)&self->spawn.settings.spawnSetting & 0x11 << data->target) != 0) {
                return;
            }
            if (*(signed char *)&self->spawn.settings.spawnSetting != 0) {
                Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
        case 5:
            if (Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(self, data) != 0) {
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            return;
        case 6:
            model = &g_models[data->target - MODEL_FIRST_INDEX];
            if ((model->flags & ENTITY_ACTIVE) == 0 || model->type != 0x25) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            /* Compares the addresses without their memory segment bits. */
            if (((uintptr_t)model->touchedEntity & 0x1fffff) == ((uintptr_t)self & 0x1fffff)) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            }
            data->goalX = model->position.components.x.parts.units;
            data->goalZ = model->position.components.z.parts.units;
            return;
    }
}
