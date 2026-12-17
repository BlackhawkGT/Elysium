#include "angles.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "model_state_views.h"
#include "norieibi.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "sound_names.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"

/* 0x800F0D00 */
uint32_t Norieibi_Variant1_StoreWallHits(Actor *self)
{
    uint32_t collision;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_X;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->wallHits |= 4;
        }
        if ((collision & COLLISION_CEILING) != 0) {
            ENTITY_START_STATE(self, 3);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800F0B48 */
void Norieibi_SetScale(Actor *self)
{
    self->scale.x = 128;
    self->scale.y = 128;
    self->scale.z = 128;
}

/* 0x800EF5D4 */
void Norieibi_Flop(Actor *self)
{
    NorieibiData *data = NORIEIBI_DATA(self);
    if (self->phase == 0) {
        *(signed char *)&data->status = -0x70;
        self->phase = 1;
        self->animation = 1;
        data->animationFrame = 0;
        self->velocity.x = 0;
        self->velocity.z = -64;
        self->velocity.y = -768;
        self->acceleration.y = 128;
        self->airborne = 1;
    }
    if ((data->wallHits & 4) != 0) {
        self->velocity.y = -768;
        NEXT_RANDOM2();
        if ((g_randomSeed & 1) != 0)
            self->rotation.heading += 64;
        else
            self->rotation.heading -= 64;
        NEXT_RANDOM2();
        if ((g_randomSeed & 1) != 0)
            self->velocity.z = -self->velocity.z;
        PlaySoundAt(SOUND_NORIEIBI_FLOP, &self->position.coordinates);
    }
    MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
}

/* 0x800F0BE8 */
uint32_t Norieibi_Variant1_MoveWithCollision(Actor *self)
{
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    int collision;
    data->wallHits = 0;
    collision = TestEntityMapCollision(self);
    if (collision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->wallHits |= 4;
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->wallHits |= NORIEIBI_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->wallHits |= NORIEIBI_CONTACT_WALL_Z;
            }
        }
    }
    QueueCollisionBody(self);
    return 0;
}

/* 0x800EFB98 */
uint32_t Norieibi_StoreWallHits(Actor *self)
{
    uint32_t collision;
    NorieibiData *data = NORIEIBI_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_X;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->wallHits |= NORIEIBI_CONTACT_WALL_Z;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->wallHits |= 4;
        }
    }
    return 0;
}

/* 0x800EF41C */
void NumberNorieibiGroup(Actor *self)
{
    int index;
    int number;
    number = (signed char)self->spawn.settings.spawnSetting + 1;
    if (number != 0) {
        index = 0;
        while (number != 0) {
            if (index == 24) {
                return;
            }
            if (((g_actors[index].flags & 3U) != 0) && (g_actors[index].type == 0x77)) {
                g_actors[index].spawn.settings.spawnSetting2 = (char)number;
                number--;
            }
            index++;
        }
    }
}

/* 0x800EF488 */
void Norieibi_CountDownSiblings(Actor *self)
{
    int index;
    int remaining;
    remaining = (signed char)self->spawn.settings.spawnSetting + 1;
    if (remaining != 0) {
        index = 0;
        while (remaining != 0) {
            if (index == 24) {
                return;
            }
            if (((g_actors[index].flags & 3U) != 0) && (g_actors[index].type == 0x77)) {
                g_actors[index].spawn.settings.spawnSetting--;
                remaining--;
            }
            index++;
        }
    }
}

/* 0x800EF4FC */
void Norieibi_ClearSiblingFlag(Actor *self)
{
    int index;
    int remaining;
    remaining = (signed char)self->spawn.settings.spawnSetting + 1;
    if (remaining != 0) {
        index = 0;
        while (remaining != 0) {
            if (index == 24) {
                return;
            }
            if (((g_actors[index].flags & 3U) != 0) && (g_actors[index].type == 0x77)) {
                g_actors[index].spawn.settings.spawnSetting2 = 0;
                remaining--;
            }
            index++;
        }
    }
}

/* 0x800F0664 */
void Norieibi_CountDownAndNumberSiblings(Actor *self)
{
    int index;
    int number;
    number = (signed char)self->spawn.settings.spawnSetting + 1;
    if (number != 0) {
        index = 0;
        while (number != 0) {
            if (index == 24) {
                return;
            }
            if (((g_actors[index].flags & 3U) != 0) && (g_actors[index].type == 0x77)) {
                g_actors[index].spawn.settings.spawnSetting2 = (char)number;
                number--;
                g_actors[index].spawn.settings.spawnSetting--;
            }
            index++;
        }
    }
}

/* 0x800EF9C8 */
int Norieibi_TakeDamage(Actor *self)
{
    NorieibiData *data = NORIEIBI_DATA(self);
    int result;
    uint32_t hit;
    uint32_t amount;
    int delta;
    result = 0;
    if ((data->secondHit.flags & HIT_DAMAGE) != 0) {
        result = 1;
    }
    hit = data->hit.flags;
    amount = hit & HIT_DAMAGE;
    if (amount != 0) {
        result++;
        if ((data->status & NORIEIBI_IGNORES_HITS) == 0) {
            delta = 0;
            if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
                self->tint = ENTITY_TINT_FLASH;
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                delta = amount;
            }
            if (AddEntityLife(self, -delta) != 0) {
                ENTITY_START_STATE(self, 3);
                return -1;
            }
        } else {
            delta = 0;
            if ((hit & HIT_HEAVY) != 0) {
                self->tint = ENTITY_TINT_FLASH;
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                delta = amount;
            }
            if (AddEntityLife(self, -delta) != 0) {
                ENTITY_START_STATE(self, 3);
                return -1;
            }
        }
    }
    return result;
}

/* 0x800EE730 */
void Norieibi_Swim(Actor *self)
{
    NorieibiData *data = NORIEIBI_DATA(self);
    int damageResult;
    self->tint = ENTITY_TINT_NORMAL;
    damageResult = Norieibi_TakeDamage(self);
    if (damageResult > 0) {
        if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
            NumberNorieibiGroup(self);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    } else if (damageResult < 0) {
        Norieibi_ExplodeAndDropPickups(self);
        return;
    }
    if (IsPlayerStandingOnEntity(self) != 0) {
        Norieibi_ClearSiblingFlag(self);
    }
    g_norieibiSwimSteps[self->step](self);
    Norieibi_MoveWithCollision(self);
    if (((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) &&
        ((data->status & NORIEIBI_IGNORES_WALLS) == 0)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EFE30 */
void Norieibi_Variant1_Init(Actor *self)
{
    uint16_t life;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    if (AttachEntityModelVariant(self, 0) == 0) {
        RemoveActor(self);
        return;
    }
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    self->statsRow += 2;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_norieibiVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->homeY = self->position.components.y.parts.units;
    data->animationFrame = 0;
    if ((signed char)g_playerUnderwater == 1) {
        ENTITY_START_STATE(self, 1);
    } else {
        ENTITY_START_STATE(self, 2);
    }
    MarkEntityCell(self->index, 0);
    Norieibi_SetScale(self);
}

CollisionShape g_norieibiVariant1CollisionShape = { -32, 32, -32, 32, -32, 32 };

#include "hit_record.h"
#include "player.h"
#include "entity_views.h"
#include "player_struct.h"
#include "math_macros.h"

/* 0x800EFC48 */
void UpdateNorieibi_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    NorieibiVariant1Data *data;
    EntityStats *stats;
    int hitState;
    int noLockOn;
    uint32_t hitKind;
    uint32_t damage;
    void *bodyPosition;
    data = NORIEIBI_VARIANT_1_DATA(self);
    Norieibi_Variant1_StoreWallHits(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_smallNorieibiStates[self->state](self);
    if ((self->flags & ENGINE_UPDATE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
    }
    UpdateAnimationRootTransform(self);
    stats = &g_entityStats[self->type][self->statsRow];
    data->hit.flags = 0;
    hitState = (signed char)data->status;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    noLockOn = ((hitState & NORIEIBI_NO_LOCK_ON) != 0) << 19;
    bodyPosition = GetModelPartPosition(self, 0);
    if (self->state != 3) {
        if ((hitState & NORIEIBI_IGNORES_HITS) != 0) {
            hitKind = HIT_ARMOR;
            damage = stats->contactDamage;
        } else if ((hitState & NORIEIBI_ATTACKING) != 0) {
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            damage = stats->attackDamage;
        } else {
            hitKind = HIT_BODY;
            damage = stats->contactDamage;
        }
        AddHitSphere(bodyPosition, &data->hit,
                     (((uint32_t)self->index << 24) | ((uint32_t)(noLockOn | HIT_CLASS_ENEMY) & 0xffffff)) | 0xa,
                     hitKind | damage);
    } else {
        AddHitSphere(bodyPosition, &data->hit,
                     (((uint32_t)self->index << 24) | ((uint32_t)(noLockOn | HIT_CLASS_ENEMY) & 0xffffff)) | 0xa,
                     HIT_TOUCH);
    }
    AddShadow((struct EntityBody *)self, 40, 672, 0);
}

/* 0x800EE2E0 */
void UpdateNorieibi(Actor *self)
{
    NorieibiData *data;
    EntityStats *stats;
    int hitState;
    int noLockOn;
    uint32_t hitKind;
    uint32_t damage;
    void *bodyPosition;
    ShortVector output;
    ShortVector offset;
    data = NORIEIBI_DATA(self);
    Norieibi_StoreWallHits(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_norieibiStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
    }
    UpdateAnimationRootTransform(self);
    stats = &g_entityStats[self->type][self->statsRow];
    hitState = (signed char)data->status;
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->secondHit.flags = 0;
    data->secondHit.x = self->previousPosition.x.parts.units;
    data->secondHit.z = self->previousPosition.z.parts.units;
    offset.y = -32;
    offset.x = 0;
    offset.z = -64;
    TransformPointByModelPart(self, 2, &offset, &output);
    noLockOn = ((hitState & NORIEIBI_NO_LOCK_ON) != 0) << 19;
    if (self->state != 3) {
        if ((hitState & NORIEIBI_IGNORES_HITS) != 0) {
            hitKind = HIT_ARMOR;
            damage = stats->contactDamage;
        } else if ((hitState & NORIEIBI_ATTACKING) != 0) {
            hitKind = HIT_KNOCKDOWN | HIT_BODY;
            damage = stats->attackDamage;
        } else {
            hitKind = HIT_BODY;
            damage = stats->contactDamage;
        }
        AddHitSphere(&output.x, &data->hit,
                     (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x14,
                     hitKind | damage);
        offset.x = 0;
        offset.y = 0;
        offset.z = -32;
        TransformPointByModelPart(self, 6, &offset, &output);
        hitKind = HIT_ARMOR;
        if (hitState & NORIEIBI_ATTACKING) {
            hitKind = HIT_ARMOR | HIT_KNOCKDOWN;
        }
        AddHitSphere(&output.x, &data->secondHit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     hitKind | stats->shotDamage);
        if ((data->status & NORIEIBI_LUNGING) == 0) {
            QueueCollisionProbe(self, 1, -1, 0);
            bodyPosition = GetModelPartPosition(self, 0);
            AddHitSphere(bodyPosition, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400019), HIT_BODY);
        } else {
            bodyPosition = GetModelPartPosition(self, 0);
            noLockOn = (self->state != 2) << 19;
            AddHitSphere(bodyPosition, &data->hit, (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | noLockOn | 0x19,
                         stats->shotDamage | (HIT_BODY | HIT_KNOCKDOWN));
        }
    } else {
        AddHitSphere(&output.x, &data->hit,
                     (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x14, HIT_TOUCH);
    }
    AddShadow((EntityBody *)self, 150, 672, 0);
}

/* 0x800EE820 */
void Norieibi_SwimAround(Actor *self)
{
    NorieibiData *data = NORIEIBI_DATA(self);
    uint32_t blocked;
    int headingDiff;
    int playerHeading;
    int value;
    uint32_t random;
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        ACTOR_DATA(self)->velocity.xy = 0;
        self->velocity.z = -128;
        data->extra.timer = 16;
    }
    if (--data->extra.timer == 0) {
        random = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        value = (random & 0xff) + 16;
        g_randomSeed = random;
        data->extra.timer = value;
        if (random & 1) {
            self->rotation.heading += 4;
        } else {
            self->rotation.heading -= 4;
        }
        data->status &= ~(NORIEIBI_IGNORES_WALLS | NORIEIBI_ATTACKING);
    }
    if ((data->status & NORIEIBI_IGNORES_WALLS) == 0) {
        blocked = FindEntityInNearbyCells((EntityBody *)self, &data->nearbyLink, 0);
        if (blocked != 0) {
            self->rotation.heading += 8;
        }
    }
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
        headingDiff = (self->rotation.heading & ANGLE_MASK) - (playerHeading & ANGLE_MASK);
        if (ANGLE_360 < headingDiff + 2048U) {
            headingDiff = (-headingDiff ^ 0xfffU) + 1;
        }
        if (headingDiff + 512U < ANGLE_90) {
            value = GetDistanceXZ((const struct EntityPosition *)PLAYER_POSITION_WORDS(&g_player),
                                  &self->position.coordinates);
            if (value - 128U < 1024 && (ABS(g_player.velocity.z) > 96 || (signed char)g_playerAirborne != 0)) {
                NumberNorieibiGroup(self);
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
        }
    } else {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    MoveEntityLocal(self, 0, 0, self->velocity.z);
}
