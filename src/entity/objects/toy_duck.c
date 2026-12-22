#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "map_piece.h"
#include "models_props.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "toy_duck_functions.h"
#include "toy_duck_steps.h"
#include "collision_angles.h"


/* 0x800EEDF0 */
int MoveToyDuckWithBounce(Model *self, unsigned heading)
{
    int bounced;
    if (TOY_DUCK_DATA(self)->status & 4) {
        bounced = -self->velocity.y;
        bounced >>= 1;
        self->velocity.y = bounced;
        self->velocity.z >>= 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800EE38C */
void UpdateToyDuck(Model *self)
{
    ToyDuckData *data;
    int sphereFlags;
    EntityBody *partner;
    ShortVector center;
    data = TOY_DUCK_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_toyDuckStates[self->state](self);
    if ((self->variant & 1) == 0) {
        if ((self->flags & ENTITY_ACTIVE) != 0) {
            sphereFlags = data->flags;
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units;
            center.z = self->position.components.z.parts.units;
            data->hit.flags = 0;
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            if ((sphereFlags & 1) == 0) {
                if ((sphereFlags & 0x10) == 0) {
                    if (g_playerAnimation != 0) {
                        AddHitSphere(&center.x, &data->hit,
                                     (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0x12)),
                                     (HIT_NO_DAMAGE_FROM_PLAYER_ATTACKS | HIT_NO_DANGER_WARNING | HIT_TOUCH));
                        AddHitSphere(&center.x, &data->hit,
                                     (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0xc)),
                                     (HIT_NO_DANGER_WARNING | HIT_TOUCH));
                    }
                } else {
                    AddHitSphere(&center.x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200008),
                                 (HIT_NO_DANGER_WARNING | HIT_TOUCH));
                }
            }
            if (data->stopped == 1) {
                QueueCollisionProbe(self, 1, -1, 0);
            }
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
        partner = self->spawn.owner;
        partner->position.coordinates = self->position.coordinates;
        self->spawn.owner->rotation.heading = data->heading;
    }
}

/* 0x800EE55C */
void ToyDuck_Init(Model *self)
{
    ToyDuckData *data;
    int type;
    EntityStats *stats;
    uint16_t life;
    uint16_t floorHeight;
    int attached;
    Model *partner;
    data = TOY_DUCK_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    type = self->type;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    stats = EntityStatsOf(type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_toyDuckCollisionShape;
    self->extraCollisionShapes = g_toyDuckExtraCollisionShapes;
    self->entityCollision = 0;
    self->touchedEntity = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[3]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    self->scale.x = 512;
    self->scale.y = 512;
    self->scale.z = 512;
    if ((self->variant & 1) != 0) {
        self->flags |= ENTITY_VISIBLE;
        self->extraCollisionShapeCount = 0;
        self->tint = ENTITY_TINT_NORMAL;
        ENTITY_START_STATE(self, 2);
        return;
    }
    self->flags &= ~ENTITY_VISIBLE;
    self->extraCollisionShapeCount = 2;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    partner = CreateStageModel();
    if (partner != 0) {
        partner->flags = 1;
        partner->spawnFlags |= 2;
        partner->type = 0x4b;
        partner->subtype = 0;
        partner->variant = 1;
        partner->statsRow = 0;
        partner->position = self->position;
        COPY_FACING(partner->rotation, self->rotation);
        partner->rotation.heading = ANGLE_270;
        partner->spawn.owner = (EntityBody *)self;
        self->spawn.owner = (EntityBody *)partner;
        goto startState;
    }
    RemoveModel(self);
    return;
startState:
    ENTITY_START_STATE(self, 1);
}

/* 0x800EE890 */
void StopToyDuck(Model *self)
{
    *(uint32_t *)&self->velocity.x = 0;
    self->velocity.z = 0;
    self->acceleration.z = 0;
}

/* 0x800EE850 */
void ToyDuck_Stop(Model *self)
{
    ToyDuckData *data = TOY_DUCK_DATA(self);
    StopToyDuck(self);
    data->flags = 0;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EE8A0 */
void ToyDuck_Rest(Model *self)
{
    ToyDuckData *data = TOY_DUCK_DATA(self);
    if (!self->phase) {
        data->flags = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->acceleration.y = 0;
        data->stopped = 1;
        ENTITY_START_PHASE(self, 1);
    }
}

/* 0x800EEE80 */
int CheckToyDuckHit(Model *self)
{
    Player *player = &g_player;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    uint32_t hit = data->hit.flags;
    if ((hit & HIT_KNOCKDOWN) != 0 && (hit & HIT_DAMAGE) != 0) {
        data->nextHeading = player->rotation.heading & ANGLE_MASK;
        return 1;
    }
    if (hit & HIT_TOUCH) {
        data->nextHeading = player->rotation.heading & ANGLE_MASK;
        return -1;
    }
    return 0;
}

/* 0x800EE8D8 */
void ToyDuck_GlideWhenHitWhileRidden(Model *self)
{
    ToyDuckData *data = TOY_DUCK_DATA(self);
    switch (self->phase) {
        case 0:
            data->flags = 0x60;
            data->heading = data->nextHeading;
            self->airborne = 0;
            if (self->velocity.z != 0) {
                self->velocity.z -= 32;
            } else {
                self->velocity.z = -256;
            }
            if (self->velocity.z < -896) {
                self->velocity.z = -896;
            }
            data->nextHeading = 10;
            data->flags |= 2;
            PlaySoundAt(SOUND_TOY_DUCK_HIT, &self->position.coordinates);
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase++;
        case 1:
            data->nextHeading--;
            if (data->nextHeading == 0) {
                data->flags &= ~2;
                self->phase++;
            }
        case 2:
            break;
        default:
            return;
    }
    if (IsPlayerStandingOnEntity(self) != 0) {
        if (g_dialogueEvent.active != 0) {
            return;
        }
        self->velocity.z++;
    } else {
        self->velocity.z += 8;
    }
    MovePositionAtHeading(&self->position.coordinates, data->heading, 0, 0, self->velocity.z);
    if (self->velocity.z > 0) {
        self->velocity.z = 0;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEEE8 */
uint32_t ToyDuck_MoveWithCollision(Model *self)
{
    int result;
    uint32_t collision;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    collision = 0;
    data->status = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->status |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->status |= 2;
        }
        if ((data->flags & TOY_DUCK_BOUNCES) != 0) {
            self->rotation.heading = data->heading;
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->status |= 4;
            }
            data->heading = self->rotation.heading;
            self->rotation.heading = 0;
            self->previousRotation.heading = 0;
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight(self);
    if (self->airborne == 0) {
        if (32 < result - self->position.components.y.parts.units) {
            data->status |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if (((data->flags & TOY_DUCK_BOUNCES) == 0) && ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->status |= 4;
    }
    return 0;
}

/* 0x800EF070 */
uint32_t ToyDuck_BounceOffCollision(Model *self)
{
    uint32_t collision;
    int reflected;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->status |= 1;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->status |= 2;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->status |= 4;
        }
        if ((data->flags & TOY_DUCK_BOUNCES) != 0) {
            self->rotation.heading = data->heading;
            reflected = ReflectHeadingOnCollision(&self->rotation, collision);
            if (reflected != 0) {
                data->status |= 4;
            }
            data->heading = self->rotation.heading;
            data->nextHeading = self->rotation.heading + ANGLE_180;
            self->rotation.heading = 0;
            self->previousRotation.heading = 0;
        }
        if ((data->status & 7) != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x800F2C7C */
CollisionShape g_toyDuckCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F2C88 */
CollisionCylinder g_toyDuckExtraCollisionShapes[1] = { { 0, 0, 0, 128, -64, 64 } };

/* 0x800EEB0C */
void ToyDuck_HopWhenBumped(Model *self)
{
    int landed;
    int speed;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->flags = 0x48;
            data->stopped = 0;
            ClearCollisionLinksForOwner(self);
            data->heading = data->nextHeading;
            speed = self->velocity.z;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            if ((speed < 0 ? -speed : speed) < 672) {
                self->velocity.z = -672;
            } else {
                self->velocity.z = -(self->velocity.z < 0 ? -self->velocity.z : self->velocity.z);
            }
            self->velocity.x = 0;
            self->velocity.y = -256;
            self->acceleration.x = 0;
            self->acceleration.y = 64;
            self->acceleration.z = 64;
            break;
        case 1:
            landed = MoveToyDuckWithBounce(self, data->heading);
            if (landed == 0) {
                return;
            }
            self->velocity.z <<= 1;
            self->airborne = 0;
            self->velocity.y = 0;
            data->flags &= ~8;
            self->phase++;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, data->heading, 0, 0, self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z >= 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EEC94 */
void ToyDuck_KnockedFlying(Model *self)
{
    int landed;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->flags = 0x4a;
            data->stopped = 0;
            ClearCollisionLinksForOwner(self);
            data->heading = data->nextHeading;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->airborne = 1;
            self->velocity.x = 0;
            self->velocity.y = -768;
            self->velocity.z = 64000;
            self->acceleration.x = 0;
            self->acceleration.y = 64;
            self->acceleration.z = 64;
            PlaySoundAt(SOUND_TOY_DUCK_HIT, &self->position.coordinates);
            break;
        case 1:
            landed = MoveToyDuckWithBounce(self, data->heading);
            if (landed == 0) {
                return;
            }
            self->velocity.z <<= 1;
            self->airborne = 0;
            self->velocity.y = 0;
            data->flags &= ~8;
            self->phase++;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, data->heading, 0, 0, self->velocity.z);
            self->velocity.z += self->acceleration.z;
            if (self->velocity.z >= 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EE704 */
void ToyDuck_RunStep(Model *self)
{
    int hit;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    if ((data->flags & 2) == 0) {
        hit = CheckToyDuckHit(self);
        if (IsPlayerStandingOnEntity(self) != 0) {
            if (hit > 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
        } else if (hit > 0) {
            self->step = 5;
            ENTITY_RESET_PHASE(self);
        } else if (hit < 0 && data->hitCooldown == 0) {
            data->hitCooldown = 8;
            self->step = 4;
            ENTITY_RESET_PHASE(self);
        }
    }
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    if (ToyDuck_BounceOffCollision(self) != 0 && data->hitCooldown == 0) {
        data->hitCooldown = 8;
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    g_toyDuckSteps[self->step](self);
    if (ToyDuck_MoveWithCollision(self) != 0) {
        self->airborne = 1;
        if ((data->flags & 8) == 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}

ModelFunc g_toyDuckSteps[6] = {
    ToyDuck_Stop,          ToyDuck_Rest,          ToyDuck_GlideWhenHitWhileRidden,
    ToyDuck_FallAndBounce, ToyDuck_HopWhenBumped, ToyDuck_KnockedFlying,
};

/* 0x800EEA68 */
void ToyDuck_FallAndBounce(Model *self)
{
    int landed;
    ToyDuckData *data = TOY_DUCK_DATA(self);
    switch (self->phase) {
        case 0:
            data->flags = 0x4b;
            *(volatile uint8_t *)(&self->phase) = 1;
            data->stopped = 0;
            ClearCollisionLinksForOwner(self);
            self->acceleration.y = 64;
            break;
        case 1:
            break;
        default:
            return;
    }
    landed = MoveToyDuckWithBounce(self, data->heading);
    if (landed != 0) {
        self->airborne = 0;
        *(volatile uint16_t *)(&self->velocity.y) = 0;
        *(volatile uint16_t *)(&data->nextHeading) = data->heading;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}
