#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "crate_records.h"
#include "world_functions.h"
#include "weapon_functions.h"
#include "stage_data.h"
#include "scene_objects.h"
#include "scene_data.h"
#include "save_state_views.h"
#include "render_data.h"
#include "player_views.h"
#include "player.h"
#include "object_functions.h"
#include "model_state_views.h"
#include "menu_data.h"
#include "hit_record.h"
#include "drache_ships.h"
#include "callbacks.h"
#include "crate_steps.h"
#include "effect_functions.h"
#include "common_model_functions.h"
#include "entity_dispatch.h"
#include "scene_entity_functions.h"
#include "pickup_states.h"
#include "explosion_particles.h"
#include "rotating_ice_blade_functions.h"
#include "sound_names.h"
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
