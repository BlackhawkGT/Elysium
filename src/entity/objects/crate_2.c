#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "drill_arm_spin_work.h"
#include "object_functions.h"
#include "player_position_words.h"
#include "player_record.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "entity_allocators.h"
#include "sound_names.h"
uint32_t BounceCrateOffWalls();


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
