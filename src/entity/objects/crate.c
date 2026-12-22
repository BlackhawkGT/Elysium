#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_model_functions.h"
#include "common_unit_work.h"
#include "crate_records.h"
#include "crate_steps.h"
#include "drache_ships.h"
#include "drill_arm_spin_work.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_dispatch.h"
#include "entity_stats.h"
#include "explosion_particles.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "long_vector_views.h"
#include "map_piece.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "object_functions.h"
#include "pickup_states.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_data.h"
#include "rotating_ice_blade_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include <INLINE_C.H>

/* 0x800F6D68 */
void Crate_Fall(Model *self)
{
    int landed;
    if (self->phase == 0) {
        self->travelHeadingData.collisionMode = 0x25;
        ENTITY_START_PHASE(self, 1);
        self->airborne = 1;
        self->spawn.settings.spawnSetting2 = 1;
        self->spawn.settings.spawnSetting4 = 0;
    }
    landed = MoveCrateInAir(self, self->rotation.heading);
    if (landed != 0) {
        PlaySoundAt((self->variant & 0xf) != 1 ? SOUND_CRATE_LAND : 0x1c5, &self->position.coordinates);
        StartCameraShakeAt(512, 16, 256, 7168, &self->position.coordinates);
        self->airborne = 0;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    Crate_UpdateMapCollision(self);
}

/* 0x800F78D8 */
void Crate_ClampPreviousHeight(Model *self)
{
    if ((self->travelHeadingData.travelHeading & 0x20) &&
        (int32_t)(self->previousPosition.y.value - self->position.components.y.value) < 0) {
        self->previousPosition.y.value = self->position.components.y.value;
    }
}

/* 0x800F7710 */
uint32_t BounceCrateOffWalls(Model *self)
{
    uint32_t collision;
    EntityRotation angles;
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & COLLISION_WALL) != 0) {
            self->targetZData.contacts = 0x21;
        }
        if ((self->travelHeadingData.travelHeading & 1) != 0) {
            angles.pitch = 0;
            angles.heading = self->moveHeading;
            angles.roll = 0;
            ReflectAnglesOnCollision(&angles, collision);
            self->moveHeading = angles.heading;
        }
    }
    if ((signed char)self->onEntity != 0) {
        self->targetZData.contacts |= 0x10;
    }
    if ((signed char)self->airborne == 0 && (signed char)self->wasOnEntity != 0 && (signed char)self->onEntity == 0) {
        self->targetZData.contacts |= 4;
        return 1;
    }
    return 0;
}

/* 0x800F71C8 */
void Crate_TumbleAndLand(Model *self)
{
    self->spawn.settings.spawnSetting2 = 1;
    if ((CRATE_DATA(self)->hit.flags & HIT_DAMAGE) != 0) {
        switch (self->variant) {
            case 0:
            case 2:
                if ((CRATE_DATA(self)->hit.flags & (HIT_BODY | HIT_TOUCH)) != 0) {
                    ENTITY_START_STATE(self, 4);
                    Crate_BreakApart(self);
                    return;
                }
                break;
            default:
                self->velocity.z = 0;
                self->pitchSpeed = -self->pitchSpeed;
                if ((self->travelHeadingData.collisionMode & 2) != 0) {
                    self->travelHeadingData.collisionMode = (self->travelHeadingData.collisionMode & ~2) | 4;
                }
                break;
        }
    }
    BounceCrateOffWalls(self);
    if ((self->targetZData.targetZ & 1) != 0) {
        self->pitchSpeed = -self->pitchSpeed;
        PlaySoundAt((self->variant & 0xf) != 1 ? SOUND_CRATE_HIT_WALL : 0x1fd, &self->position.coordinates);
        if ((self->targetZData.targetZ & 0x20) != 0) {
            self->velocity.z = 0;
        } else {
            self->velocity.z >>= 2;
        }
        if ((self->travelHeadingData.collisionMode & 2) != 0) {
            self->travelHeadingData.collisionMode = (self->travelHeadingData.collisionMode & ~2) | 4;
        }
    }
    self->rotation.pitch += self->pitchSpeed;
    if (self->rotation.pitch > 256) {
        self->rotation.pitch = 256;
    }
    if (self->rotation.pitch < -256) {
        self->rotation.pitch = -256;
    }
    if (MoveCrateInAir(self, self->moveHeading) != 0) {
        PlaySoundAt((self->variant & 0xf) != 1 ? SOUND_CRATE_LAND : 0x1c5, &self->position.coordinates);
        StartCameraShakeAt(768, 128, 512, 2048, &self->position.coordinates);
        self->rotation.pitch = 0;
        self->airborne = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        self->pitchSpeed = 0;
        ENTITY_START_STATE(self, 1);
        if (AreCrateAndSupportOnEntities(self) != 0) {
            ENTITY_START_STATE(self, 4);
        }
    }
    Crate_UpdateMapCollision(self);
}

/* 0x800F6714 */
void UpdateCrate(Model *self)
{
    EntityStats *stats = g_entityVariantStats[self->type] + (self->variant & 0x7f);
    CrateData *hitResult = CRATE_DATA(self);
    PaddedShortVector center;
    int collisionFlags;
    int height;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    g_crateStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    Crate_ClampPreviousHeight(self);
    self->wasOnEntity = self->onEntity;
    if ((self->targetZData.targetZ & 8) &&
        GetDistance3D(&self->position.coordinates, &g_player.position.coordinates) > g_drawDistance * 4) {
        RemoveModel(self);
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        HeightRange *heightLimits = g_crateHeightLimits + (self->variant & 0x7f);
        height = self->position.components.y.parts.units;
        if ((heightLimits->lo > height || heightLimits->hi < height) &&
            IsOffScreenAndFar(&self->position.coordinates, 0) != 0) {
            RemoveModel(self);
            return;
        }
    }
    collisionFlags = self->travelHeadingData.collisionMode;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units - 80;
    center.z = self->position.components.z.parts.units;
    hitResult->hit.flags = 0;
    hitResult->hit.x = self->previousPosition.x.parts.units;
    hitResult->hit.z = self->previousPosition.z.parts.units;
    if ((collisionFlags & 8) == 0) {
        switch ((unsigned int)collisionFlags & 6) {
            case 0:
            case 6:
                AddHitSphere(&center.x, &hitResult->hit,
                             (uint32_t)self->index << 24 |
                                 (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | (HIT_CLASS_OBJECT | 0x16)),
                             HIT_NO_DANGER_WARNING | HIT_TOUCH);
                break;
            case 2:
                AddHitSphere(&center.x, &hitResult->hit,
                             (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x200016),
                             stats->contactDamage | HIT_BODY);
                break;
            case 4:
                AddHitSphere(&center.x, &hitResult->hit,
                             (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | 0x600016),
                             stats->attackDamage | (HIT_BODY | HIT_KNOCKDOWN));
                break;
        }
    }
    if (collisionFlags & CRATE_CHECK_COLLISION) {
        QueueCollisionProbe(self, 1, -1, 0);
    }
    if (collisionFlags & CRATE_SOLID_BODY) {
        QueueCollisionBody(self);
    }
    if ((signed char)self->airborne != 0) {
        AddShadow((struct EntityBody *)self, 75, 256, 1);
    }
}

/* 0x800F78A4 */
int AreCrateAndSupportOnEntities(Model *self)
{
    if (self->onEntity != 0 && self->groundEntity->onEntity != 0) {
        return 1;
    }
    return 0;
}

/* 0x80105BE4 */
HeightRange g_crateHeightLimits[5] = {
    { -2816, -1024 }, { -32768, 32767 }, { -32768, 32767 }, { -32768, 32767 }, { -32768, 32767 },
};

extern ModelFunc g_crateCarriedSteps[];

/* 0x800F7074 */
void Crate_RunCarriedSteps(Model *self)
{
    ENTITY_HANDLER(self, g_crateCarriedSteps, step)(self);
}

extern ModelFunc g_crateLaunchedSteps[];

/* 0x800F73D0 */
void Crate_RunLaunchedSteps(Model *self)
{
    ENTITY_HANDLER(self, g_crateLaunchedSteps, step)(self);
}

/* 0x800F6C7C */
void Crate_RestOnGround(Model *self)
{
    if (self->phase == 0) {
        self->travelHeadingData.collisionMode = 0x10;
        if (self->onEntity != 0) {
            self->travelHeadingData.collisionMode = 0x30;
        }
        self->airborne = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        ENTITY_START_PHASE(self, 1);
        self->rotation.heading = (self->rotation.heading + 8) & 0xff8;
        self->spawn.settings.spawnSetting = 0;
        self->spawn.settings.spawnSetting2 = 0;
        self->spawn.settings.spawnSetting4 = 0;
    }
    if ((signed char)self->wasOnEntity != 0) {
        if (self->onEntity == 0) {
            self->acceleration.y = 64;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
    } else if (self->onEntity == 0) {
        if (GetEntityFloorHeight(self) - self->position.components.y.parts.units > 8) {
            ClearCollisionLinksForOwner(self);
            self->acceleration.y = 64;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800F764C */
int Crate_UpdateMapCollision(Model *self)
{
    EntityRotation angles;
    uint32_t collision;
    int mapHit;
    self->targetZData.contacts = 0;
    mapHit = TestEntityMapCollision(self);
    if (mapHit & 0x20000000) {
        self->targetZData.contacts |= 8;
    }
    if (mapHit < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        if (collision & COLLISION_WALL) {
            self->targetZData.contacts = 1;
        }
        if (self->travelHeadingData.travelHeading & 1) {
            angles.pitch = 0;
            angles.heading = self->moveHeading;
            angles.roll = 0;
            if (ReflectAnglesOnCollision(&angles, collision)) {
                self->targetZData.contacts |= 2;
            }
            self->moveHeading = angles.heading;
        }
    }
    return 0;
}

/* 0x800F7598 */
int MoveCrateInAir(Model *self, int heading)
{
    if ((self->targetZData.contacts & 0x12) != 0 || self->airborne == 0) {
        self->velocity.y = -self->velocity.y >> 2;
        self->velocity.z >>= 2;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    if (self->velocity.y > 2048) {
        self->velocity.y = 2048;
    }
    return 0;
}

/* 0x800F6E1C */
void Crate_KnockedFlying(Model *self)
{
    CrateData *data = CRATE_DATA(self);
    EntityStats *stats;
    int heading;
    int throwDistance;
    EntityPosition landingSpot;
    stats = g_entityVariantStats[self->type] + (self->variant & 0x7f);
    BounceCrateOffWalls(self);
    if (self->phase == 0) {
        self->travelHeadingData.timer = 101;
        ENTITY_START_PHASE(self, 1);
        self->moveHeading = data->spinWordData.halves.spin & 0xfff;
        heading = self->moveHeading;
        throwDistance = stats->hitRadiusData.hitReputationCost * 512;
        landingSpot.z.parts.units = (-*(rcossin_tbl + (heading & ANGLE_MASK) * 2 + 1) * throwDistance >> 12) +
                                    self->position.components.z.parts.units;
        landingSpot.y.value = self->position.components.y.value;
        landingSpot.x.parts.units =
            (-rcossin_tbl[(heading & ANGLE_MASK) * 2] * throwDistance >> 12) + self->position.components.x.parts.units;
        self->velocity.z = -1536;
        self->velocity.y = CalcArcSpeedY(&self->position.coordinates, &landingSpot, 1536, 48, -1);
        if ((data->spinWordData.spinWord & 0xffff0000) == 0) {
            self->velocity.z = 0;
        }
        self->acceleration.y = 48;
        self->airborne = 1;
        self->pitchSpeed = 16;
        self->onEntity = 0;
        ClearCollisionLinksForOwner(self);
        self->spawn.settings.spawnSetting2 = 1;
        self->spawn.settings.spawnSetting4 = 0;
    }
    if ((self->targetZData.targetZ & 1) != 0) {
        self->pitchSpeed = -self->pitchSpeed;
        self->velocity.z = 0;
        PlaySoundAt((self->variant & 0xf) != 1 ? SOUND_CRATE_HIT_WALL : 0x1fd, &self->position.coordinates);
    }
    self->rotation.pitch += self->pitchSpeed;
    if (self->rotation.pitch > 256) {
        self->rotation.pitch = 256;
    }
    if (self->rotation.pitch < -256) {
        self->rotation.pitch = -256;
    }
    if (MoveCrateInAir(self, self->moveHeading) != 0) {
        PlaySoundAt((self->variant & 0xf) != 1 ? SOUND_CRATE_LAND : 0x1c5, &self->position.coordinates);
        StartCameraShakeAt(512, 16, 256, 7168, &self->position.coordinates);
        self->rotation.pitch = 0;
        self->airborne = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        self->pitchSpeed = 0;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    Crate_UpdateMapCollision(self);
}

/* 0x800F750C */
void Crate_BreakApart(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *smoke = CreateCommonModel();
    if (smoke) {
        smoke->flags = 1;
        smoke->type = 7;
        smoke->variant = 0;
        smoke->spawnFlags |= 2;
        smoke->position.coordinates = self->position.coordinates;
        smoke->spawn.values.spawnValue = 96;
        smoke->position.components.y.parts.units -= 80;
        smoke->spawn.values.spawnValue2 = 0;
    }
    ClearCollisionLinksForOwner(self);
    RemoveModel(self);
}

/* 0x800F40CC */
void Crate_WaitForLaunch(Model *self)
{
    int delta;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (self->phase == 0) {
        self->travelHeadingData.collisionMode = 0x59;
        *(uint32_t *)&self->velocity = 0;
        *(uint32_t *)&self->velocity.z = 0;
        if ((signed char)self->spawn.settings.spawnSetting & 0x80) {
            self->travelHeadingData.collisionMode |= CRATE_SOLID_BODY;
        }
        ENTITY_START_PHASE(self, 1);
    }
    if ((self->spawn.settings.spawnSetting & 0x7f) == 2) {
        self->moveHeading = self->rotation.heading;
        delta = self->position.components.x.parts.units - self->previousPosition.x.parts.units;
        self->previousPosition.x.parts.units = self->position.components.x.parts.units + delta * 256;
        delta = self->position.components.y.parts.units - self->previousPosition.y.parts.units;
        self->previousPosition.y.parts.units = self->position.components.y.parts.units + delta * 256;
        delta = self->position.components.z.parts.units - self->previousPosition.z.parts.units;
        self->travelHeadingData.collisionMode = 0x65;
        self->acceleration.y = 64;
        self->airborne = 1;
        self->pitchSpeed = 16;
        self->entityCollision = 0;
        self->targetZData.contacts = 0;
        self->previousPosition.z.parts.units = self->position.components.z.parts.units + delta * 256;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Crate_TumbleAndLand(self);
    }
}

/* 0x800F77E0 */
uint32_t Crate_TakeDamage(Model *self)
{
    uint32_t result;
    uint32_t hit;
    uint32_t kind;
    int damage;
    EntityStats *stats;
    result = 0;
    kind = self->variant & 0x7f;
    hit = CRATE_DATA(self)->hit.flags;
    stats = &g_entityVariantStats[self->type][kind];
    damage = hit & HIT_DAMAGE;
    if (damage != 0 && (hit & (HIT_ATTACK | HIT_FROM_PLAYER)) != 0) {
        if ((kind == 1 || kind == 2) && (damage >= stats->stunDamage || (hit & HIT_HEAVY) != 0)) {
            result = 2;
        }
        switch (kind) {
            case 0:
            case 2:
                self->tint = ENTITY_TINT_FLASH;
                if (AddEntityLife(self, -damage) != 0) {
                    result = 1;
                }
        }
    }
    return result;
}

/* 0x80105BCC */
CollisionShape g_crateCollisionShape = { -80, 80, -160, 0, -80, 80 };

/* 0x80105BD8 */
CollisionCylinder g_crateExtraCollisionShapes[1] = { { 0, 0, 0, 48, -160, 160 } };

/* 0x800F6A08 */
void Crate_Init(Model *self)
{
    uint8_t variant = self->variant & 0x7f;
    EntityStats *stats;
    SmallEntity *child;
    unsigned life;
    uint8_t originalVariant;
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    stats = g_entityVariantStats[self->type];
    life = stats[self->variant & 0x7f].life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->travelHeadingData.collisionMode = 0;
    self->targetZData.contacts = 0;
    self->spawn.settings.spawnSetting4 = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = &g_crateCollisionShape;
    self->extraCollisionShapes = g_crateExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->acceleration.y = 64;
    child = CreateSmallEntity();
    if (child != 0) {
        child->flags = 1;
        child->type = 0x14;
        child->spawnFlags |= 6;
        child->spawn.settings.spawnSetting = self->index;
        child->spawn.settings.spawnSetting2 = 0x25;
        child->spawn.settings.spawnSetting3 = self->spawnFlags;
    }
    originalVariant = self->variant;
    ENTITY_START_STATE(self, 1);
    if ((originalVariant & 0x80) != 0) {
        self->spawn.settings.spawnSetting4 = 1;
        ENTITY_START_STATE(self, 3);
        self->spawn.settings.spawnSetting = 1;
    }
}

/* 0x800F70B0 */
void Crate_HoldUntilThrown(Model *self)
{
    uint16_t playerHeading;
    uint32_t release;
    LongVectorHalves orientation;
    Player *player = &g_player;
    if (self->phase == 0) {
        self->travelHeadingData.collisionMode = 0x49;
        self->spawn.settings.spawnSetting2 = 1;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&orientation.vector, 0, -256, -768);
            self->velocity.x = 0;
            self->velocity.y = orientation.halves.y.low;
            self->velocity.z = orientation.halves.z.low;
            self->travelHeadingData.collisionMode = 99;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            self->travelHeadingData.collisionMode = 0x61;
        }
        self->acceleration.y = 64;
        playerHeading = player->rotation.heading;
        self->rotation.heading = player->rotation.heading;
        self->moveHeading = playerHeading;
        self->airborne = 1;
        self->pitchSpeed = 16;
        self->entityCollision = 0;
        self->targetZData.contacts = 0;
        self->spawn.settings.spawnSetting4 = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Crate_TumbleAndLand(self);
    }
}

/* 0x800F6B50 */
void Crate_RunGroundSteps(Model *self)
{
    switch (Crate_TakeDamage(self)) {
        case 1:
            ENTITY_START_STATE(self, 4);
            Crate_BreakApart(self);
            break;
        case 2:
            if ((self->travelHeadingData.travelHeading & 0x40) == 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
        default:
            g_crateGroundSteps[(uint8_t)self->step](self);
            if ((self->spawn.settings.spawnSetting & 0x7f) == 1) {
                ENTITY_START_STATE(self, 3);
                self->spawn.settings.spawnSetting4 = 1;
                self->travelHeadingData.collisionMode = (self->travelHeadingData.collisionMode | 8) & ~0x30;
                self->onEntity = 0;
                ClearCollisionLinksForOwner(self);
                return;
            }
            if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
                if (TryPlayerLiftEntity(self, 0) != 0) {
                    ENTITY_START_STATE(self, 2);
                    self->spawn.settings.spawnSetting4 = 1;
                    self->travelHeadingData.collisionMode = (self->travelHeadingData.collisionMode | 8) & ~0x30;
                    self->onEntity = 0;
                    ClearCollisionLinksForOwner(self);
                    self->spawn.settings.spawnSetting2 = 1;
                    return;
                }
            }
            break;
    }
}
