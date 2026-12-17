#include "angles.h"
#include "balfura_effects.h"
#include "balfura_geetz_gatz_data.h"
#include "balfura_callbacks.h"
#include "callbacks_entity.h"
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
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800F811C */
void Balfura_AnimateUntilRemoved(Actor *self)
{
    BalfuraData *data = BALFURA_DATA(self);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                          (int)(signed char)self->spawn.settings.spawnSetting4);
    } else {
        StepPrimaryAnimation(self);
    }
    if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
        data->parent->spawn.settings.spawnSetting &= ~GALGALFUMMI_ARENA_BALFURA_PRESENT;
        RemoveActor(self);
    }
}

/* 0x800F7C0C */
void Balfura_Init(Actor *self)
{
    BalfuraData *data = BALFURA_DATA(self);
    EntityStats **last;
    int life;
    uint32_t random;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->velocity, &self->entityCollision);
    last = &data->stats;
    ZeroWordRange(&data->statusData.status, last);
    data->stats = g_entityStats[self->type];
    self->velocity.y = 128;
    self->velocity.z = 0;
    life = data->stats->life;
    self->animation = 0;
    self->spawn.settings.spawnSetting4 = 0;
    self->maxLife = (uint16_t)life;
    self->life = (uint16_t)life;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    Balfura_SpawnAttachedGlow(self);
    self->state = 1;
    random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
    g_randomSeed = random;
    ENTITY_START_PHASE(self, random & 0x707);
    data->timer = 60;
}

/* 0x800F8814 */
void Balfura_SpawnAttachedGlow(Actor *owner)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->spawnFlags |= 6;
        unit->type = 6;
        unit->variant = 1;
        ENTITY_SET_STATE(unit, 0);
        unit->phase = 16;
        unit->subPhase = 0;
        unit->spawn.owner = (EntityBody *)owner;
        unit->position.x = 0;
        unit->position.y = 0;
        unit->position.z = -96;
        unit->extra.part = 0;
    }
}

/* 0x800F7BB4 */
void UpdateBalfura(Actor *self)
{
    g_balfuraStates[self->state](self);
    AddShadow((struct EntityBody *)self, 64, 256, 0);
}

/* 0x800F8564 */
void Balfura_FlyToFixedPoint(Actor *self)
{
    short value;
    int turnSpeed;
    BalfuraData *data = BALFURA_DATA(self);
    if (data->distanceXZ > 512) {
        value = self->rotation.heading - data->headingToPoint;
        if (value >= ANGLE_180) {
            value -= ANGLE_360;
        }
        if (value < -ANGLE_180) {
            value += ANGLE_360;
        }
        if (value > 128) {
            if (self->turnSpeed > -32) {
                ACTOR_DATA(self)->turning.turnAcceleration = -2;
            } else {
                self->turnAcceleration = 0;
            }
        } else if (value < -128) {
            if (self->turnSpeed < 32) {
                self->turnAcceleration = 2;
            } else {
                self->turnAcceleration = 0;
            }
        } else {
            turnSpeed = self->turnSpeed;
            if (turnSpeed - 2 >= 0) {
                ACTOR_DATA(self)->turning.turnAcceleration = -2;
            } else if (turnSpeed + 2 <= 0) {
                self->turnAcceleration = 2;
            } else {
                self->turnSpeed = 0;
                self->turnAcceleration = 0;
            }
        }
    } else {
        turnSpeed = self->turnSpeed;
        if (turnSpeed - 2 >= 0) {
            ACTOR_DATA(self)->turning.turnAcceleration = -2;
        } else if (turnSpeed + 2 <= 0) {
            self->turnAcceleration = 2;
        } else {
            self->turnSpeed = 0;
            self->turnAcceleration = 0;
        }
    }
    if (data->distanceXZ < 512) {
        data->statusData.status |= 4;
    }
    if ((data->statusData.status & 4) == 0)
        value = 256;
    else
        value = 0;
    if (self->velocity.z - 4 < value) {
        self->acceleration.z = 4;
    } else if (self->velocity.z + 4 > value) {
        self->acceleration.z = -4;
    } else {
        self->velocity.z = value;
        self->acceleration.z = 0;
    }
    if ((data->statusData.status & 1) == 0) {
        if (-1024 <= self->position.components.y.parts.units) {
            data->statusData.status |= 1;
            data->bobTimerData.bobTimer = 1;
            self->acceleration.y = -8;
        }
    } else {
        if (data->bobTimerData.bobTimer < 32) {
            self->acceleration.y = -8;
        } else {
            self->acceleration.y = 8;
        }
        data->bobTimerData.bobTimer = (data->bobTimerData.bobTimer + 1) & 0x3f;
    }
    if ((data->statusData.status & 8) == 0) {
        data->statusData.status &= ~4u;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x80106A38 */
ActorFunc g_balfuraStates[4] = { Balfura_Init, Balfura_RunFlightSteps, Balfura_Die, Balfura_AnimateUntilRemoved };
