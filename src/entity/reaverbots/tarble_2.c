#include "player.h"
#include "effects_small.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "menu_data.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "sharukurusu_tarble.h"
#include "weapon_functions.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "game_macros.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "tarble_steps.h"
#include "wrapped_weapon_updates.h"

/* 0x800F1864 */
int Tarble_TakeDamage(Actor *self, int unused)
{
    uint32_t hit;
    int damage;
    int damageTaken;
    TarbleData *data = (TarbleData *)&self->data;
    hit = TARBLE_DATA(self)->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        damageTaken = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            damageTaken = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            damageTaken = damage;
        }
        if ((hit & HIT_HEAVY) != 0) {
            ResetScale(self);
            data->fallHeading = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            damageTaken = damage;
            switch (self->variant) {
                case 0:
                    self->step = 9;
                    ENTITY_RESET_PHASE(self);
                    break;
                case 1:
                    self->step = 5;
                    ENTITY_RESET_PHASE(self);
                    break;
            }
        }
        if (AddEntityLife(self, -damageTaken) != 0) {
            switch (self->variant) {
                case 0:
                    if ((hit & HIT_HEAVY) != 0) {
                        self->step = 9;
                        ENTITY_RESET_PHASE(self);
                    } else {
                        ENTITY_START_STATE(self, 4);
                    }
                    break;
                case 1:
                    ENTITY_START_STATE(self, 4);
                    break;
            }
            return -1;
        }
    }
    return 0;
}

/* 0x800F19A4 */
uint32_t Tarble_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    TarbleData *data = TARBLE_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= TARBLE_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= TARBLE_CONTACT_WALL_Z;
        }
        if ((data->status & TARBLE_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->contact |= TARBLE_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= TARBLE_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if ((signed char)self->airborne == 0) {
        if (result - self->position.components.y.parts.units > 16) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        QueueCollisionBody(self);
        return 0;
    }
    if ((data->status & TARBLE_BOUNCES) == 0 && (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    QueueCollisionBody(self);
    return 0;
}

/* 0x800EFB38 */
void Tarble_Init(Actor *self)
{
    TarbleData *data;
    int type;
    EntityStats *stats;
    int floorHeight;
    int attached;
    int value;
    int life;
    data = (TarbleData *)&self->data;
    self->flags |= ENTITY_VISIBLE;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    value = self->engineFlags;
    self->rotation.pitch = 0;
    type = self->type;
    self->rotation.roll = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags = value | ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_tarbleCollisionShape;
    self->extraCollisionShapes = g_tarbleExtraCollisionShapes;
    switch (self->variant) {
        case 0:
            self->extraCollisionShapeCount = 2;
            break;
        case 1:
            self->extraCollisionShapeCount = 0;
            break;
    }
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->bouncesLeft = (NEXT_RANDOM2() & 3) + 1;
    data->pose = 0;
    switch (self->variant) {
        case 0:
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
            ENTITY_START_STATE(self, 1);
            break;
        case 1:
            ENTITY_START_STATE(self, 2);
            break;
    }
    if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
        TrackSpawnFromActiveSpawner((unsigned char *)self, (short)(signed char)self->spawn.settings.spawnSetting4);
    }
}

/* 0x80107ADC */
CollisionShape g_tarbleCollisionShape = { -32, 32, -160, 0, -32, 32 };
