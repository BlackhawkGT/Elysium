#include "angles.h"
#include "balfura_callbacks.h"
#include "balfura_effects.h"
#include "balfura_geetz_gatz_data.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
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
#include "player_struct.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F7D08 */
void Balfura_RunFlightSteps(Actor *self)
{
    uint32_t hit;
    uint32_t damage;
    short here[3];
    short point[3];
    BalfuraData *data = BALFURA_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    here[0] = self->position.components.x.parts.units;
    here[1] = self->position.components.y.parts.units;
    here[2] = self->position.components.z.parts.units;
    point[0] = g_player.position.components.x.parts.units;
    point[1] = g_player.position.components.y.parts.units;
    point[2] = g_player.position.components.z.parts.units;
    data->distance = GetDistance3DShort((struct ShortVector *)point, (struct ShortVector *)here);
    point[0] = 512;
    point[1] = -1024;
    point[2] = 0;
    data->distanceXZ = (short)GetDistanceXZShort(point, here);
    data->headingToPoint = (short)GetHeadingToShort(point, here);
    if ((data->parent->spawn.settings.spawnSetting & GALGALFUMMI_ARENA_BOSS_BELOW_HALF_LIFE) != 0 &&
        (data->statusData.status & 1) != 0) {
        data->statusData.status |= 8;
    }
    if ((data->statusData.status & 4) != 0) {
        data->parent->spawn.settings.spawnSetting |= GALGALFUMMI_ARENA_BALFURA_AT_CENTER;
    }
    g_balfuraFlightSteps[self->step](self);
    if (data->headingToPoint >= ANGLE_180) {
        data->headingToPoint -= ANGLE_360;
    }
    if (self->rotation.heading >= ANGLE_180) {
        self->rotation.heading -= ANGLE_360;
    }
    if (self->rotation.heading < -ANGLE_180) {
        self->rotation.heading += ANGLE_360;
    }
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    self->rotation.heading = (self->rotation.heading + (self->turnSpeed += self->turnAcceleration)) & ANGLE_MASK;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, -self->velocity.z);
    if (TestEntityMapCollision(self) < 0 &&
        (MoveEntityWithMapCollision((struct EntityBody *)self) & COLLISION_WALL) != 0) {
        self->position.coordinates = self->previousPosition;
    }
    if ((data->hit.flags & HIT_ATTACK) != 0 && self->step != 0) {
        self->spawn.settings.spawnSetting2 = 1;
        self->state = 3;
    } else {
        hit = data->hit.flags;
        damage = 0;
        if ((hit & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
            damage = hit & HIT_DAMAGE;
            self->tint = ENTITY_TINT_FLASH;
        }
        if (damage != 0 && AddEntityLife(self, -damage) != 0) {
            data->parent->spawn.settings.spawnSetting &= ~GALGALFUMMI_ARENA_BALFURA_PRESENT;
            self->state = 2;
            data->timer = 20;
        }
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
    } else {
        StepPrimaryAnimation(self);
    }
    AddBalfuraHitSphere(self);
}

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

/* 0x800F8030 */
void Balfura_Die(Actor *self)
{
    BalfuraData *data = BALFURA_DATA(self);
    Model *model;
    data->timer--;
    if (data->timer == 0) {
        RemoveActor(self);
        return;
    }
    if (data->timer == 19) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 7;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.value = self->position.components.x.value;
            model->position.components.y.value = self->position.components.y.value;
            model->position.components.z.value = self->position.components.z.value;
            model->spawn.values.spawnValue = 128;
            model->spawn.values.spawnValue2 = 0;
        }
        DropPickups(&self->position.coordinates, (uint32_t)data->stats->dropTable);
        self->flags &= ~ENTITY_VISIBLE;
    }
    AddBalfuraHitSphere(self);
}

/* 0x80106A38 */
ActorFunc g_balfuraStates[4] = { Balfura_Init, Balfura_RunFlightSteps, Balfura_Die, Balfura_AnimateUntilRemoved };

/* 0x800F8784 */
void AddBalfuraHitSphere(Actor *self)
{
    uint16_t center[3];
    BalfuraData *data;
    int noLockOn;
    data = BALFURA_DATA(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    noLockOn = data->distance;
    if (noLockOn >= 3072)
        noLockOn = HIT_NO_LOCK_ON;
    else
        noLockOn = 0;
    AddHitSphere(center, &data->hit, ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | noLockOn | 0x10,
                 HIT_KNOCKDOWN | HIT_BODY | 1);
}

/* 0x800EADC4 */
void Balfura_FlyAround(Actor *self)
{
    BalfuraData *data = BALFURA_DATA(self);
    short angle;
    ShortVector position;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if (position.x < -1024 || position.x > 2048 || position.z < -1536 || position.z > 1536) {
        data->timer = 1;
        data->statusData.status |= 2;
        ENTITY_START_PHASE(self, 0x808);
    } else {
        data->statusData.status &= ~2;
        if (--data->timer == 0) {
            data->timer = 60;
            ENTITY_START_PHASE(self, NEXT_RANDOM2() & 0x707);
        }
    }
    if (position.y < -1536) {
        self->subPhase = 7;
    }
    switch (self->phase) {
        case 0:
        case 1:
        center:
            if (self->turnSpeed - 2 >= 0) {
                ACTOR_DATA(self)->turning.turnAcceleration = -2;
            } else if (self->turnSpeed + 2 <= 0) {
                self->turnAcceleration = 2;
            } else {
                self->turnSpeed = 0;
                self->turnAcceleration = 0;
            }
            break;
        case 2:
        case 3:
        case 4:
            angle = 1 << (self->phase - 1);
        right:
            if (self->turnSpeed < angle) {
                self->turnAcceleration = 2;
            } else {
                self->turnAcceleration = 0;
            }
            break;
        case 5:
        case 6:
        case 7:
            angle = 1 << (self->phase - 4);
        left:
            if (self->turnSpeed > -angle) {
                ACTOR_DATA(self)->turning.turnAcceleration = -2;
            } else {
                self->turnAcceleration = 0;
            }
            break;
        case 8:
            angle = self->rotation.heading - data->headingToPoint;
            if (angle >= ANGLE_180) {
                angle -= ANGLE_360;
            }
            if (angle < -ANGLE_180) {
                angle += ANGLE_360;
            }
            if (angle > 128) {
                angle = 32;
                goto left;
            }
            if (angle < -128) {
                angle = 32;
                goto right;
            }
            goto center;
    }
    switch (self->subPhase) {
        case 0:
        case 1:
        case 2:
            if (self->velocity.z - 4 < 512) {
                self->acceleration.z = 4;
            } else {
                self->velocity.z = 512;
                self->acceleration.z = 0;
            }
            break;
        case 3:
        case 4:
            if (self->velocity.z - 4 < 384) {
                self->acceleration.z = 4;
            } else if (self->velocity.z + 4 > 384) {
                self->acceleration.z = -4;
            } else {
                self->velocity.z = 384;
                self->acceleration.z = 0;
            }
            break;
        case 5:
        case 6:
            if (self->velocity.z - 4 < 256) {
                self->acceleration.z = 4;
            } else if (self->velocity.z + 4 > 256) {
                self->acceleration.z = -4;
            } else {
                self->velocity.z = 256;
                self->acceleration.z = 0;
            }
            break;
        case 7:
            if (self->velocity.z - 4 < 128) {
                self->acceleration.z = 4;
            } else if (self->velocity.z + 4 > 128) {
                self->acceleration.z = -4;
            } else {
                self->velocity.z = 128;
                self->acceleration.z = 0;
            }
            break;
        case 8:
            if (self->velocity.z + 8 > 128) {
                self->acceleration.z = -8;
            } else {
                self->velocity.z = 128;
                self->acceleration.z = 0;
            }
            break;
    }
    if ((data->statusData.status & 1) == 0) {
        if (self->position.components.y.parts.units >= -1024) {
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
    if (data->statusData.status & 8) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}
