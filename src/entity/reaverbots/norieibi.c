#include "actor_animation_status.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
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
#include "hit_record.h"
#include "life_and_energy.h"
#include "math_macros.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "norieibi.h"
#include "norieibi_state1.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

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

/* 0x800F06DC */
void Norieibi_Variant1_OutOfWater(Actor *self)
{
    int damageResult;
    self->tint = ENTITY_TINT_NORMAL;
    if ((NORIEIBI_VARIANT_1_DATA(self)->status & NORIEIBI_IGNORES_HITS) == 0) {
        damageResult = Norieibi_Variant1_TakeDamage(self);
        if (damageResult < 0) {
            Norieibi_Variant1_ExplodeAndDropPickups(self);
            return;
        }
    }
    g_norieibiVariant1OutOfWaterSteps[self->step](self);
    Norieibi_Variant1_MoveWithCollision(self);
}

/* 0x800EE608 */
void Norieibi_Init(Actor *self)
{
    uint32_t result;
    int life;
    NorieibiData *data = NORIEIBI_DATA(self);
    result = AttachEntityModelVariant(self, 0);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
    life = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_norieibiCollisionShape;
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
    MarkEntityCell((uint32_t)self->index, 0);
    ResetScale(self);
}

/* 0x800EF568 */
void Norieibi_OutOfWater(Actor *self)
{
    int damageResult;
    self->tint = ENTITY_TINT_NORMAL;
    damageResult = Norieibi_TakeDamage(self);
    if (damageResult < 0) {
        Norieibi_ExplodeAndDropPickups(self);
        return;
    }
    g_norieibiOutOfWaterSteps[self->step](self);
    Norieibi_MoveWithCollision(self);
}

/* 0x800F0058 */
void Norieibi_Variant1_SwimAround(Actor *self)
{
    uint32_t value;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        self->velocity.z = -128;
        *(uint32_t *)&self->velocity = 0;
        data->extra.timer = 16;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        NEXT_RANDOM2();
        value = g_randomSeed & 0xff;
        data->extra.timer = value + 16;
        if ((value & 1) != 0) {
            self->rotation.heading += 4;
        } else {
            self->rotation.heading -= 4;
        }
    }
    value = FindEntityInNearbyCells((EntityBody *)self, &data->nearbyLink, 0);
    if (value != 0) {
        self->rotation.heading += 16;
    }
    if ((data->hit.flags & HIT_TOUCH) != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
}

CollisionShape g_norieibiCollisionShape = { -96, 96, -64, 64, -96, 96 };

/* 0x800EFF64 */
void Norieibi_Variant1_Swim(Actor *self)
{
    int damageResult;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);

    self->tint = ENTITY_TINT_NORMAL;
    if ((data->status & NORIEIBI_IGNORES_HITS) == 0) {
        damageResult = Norieibi_Variant1_TakeDamage(self);
        if (damageResult > 0) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        } else if (damageResult < 0) {
            Norieibi_Variant1_ExplodeAndDropPickups(self);
            return;
        }
    }
    g_norieibiVariant1SwimSteps[self->step](self);
    Norieibi_Variant1_MoveWithCollision(self);
    if (((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) &&
        ((data->status & NORIEIBI_IGNORES_WALLS) == 0)) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0260 */
void Norieibi_Variant1_DashAtPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int result;
    NorieibiVariant1Data *data;
    short value;
    short headingToPlayer;
    int rise;
    data = NORIEIBI_VARIANT_1_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 4;
            self->animation = 0;
            data->animationFrame = 0;
            ACTOR_DATA(self)->velocity.xy = 0;
            self->spawn.settings.spawnSetting2 = 0;
            self->phase = 1;
            PlaySoundAt(SOUND_SMALL_NORIEIBI_DASH, &self->position.coordinates);
        case 1:
            break;
        default:
            return;
    }
    switch (self->subPhase) {
        case 0:
            self->animation = 4;
            data->extra.timer = 48;
            self->velocity.z = -768;
            data->status |= NORIEIBI_ATTACKING;
            result =
                GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) / (self->velocity.z >> 4);
            if (result != 0) {
                rise = (self->position.components.y.parts.units - g_player.position.components.y.parts.units + 128) /
                       result;
                self->velocity.y = rise << 4;
                value = rise << 4;
                if (ABS(value) > 128) {
                    if (self->velocity.y > 0)
                        self->velocity.y = 128;
                    else
                        self->velocity.y = -128;
                }
            } else {
                self->velocity.y = 0;
            }
            self->subPhase++;
        case 1:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->animation = 5;
                self->subPhase++;
            }
        case 2:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->headPitchData.targetHeading = headingToPlayer;
            if (TurnEntityToward(self, headingToPlayer, 256) == 0 || (data->hit.flags & HIT_TOUCH) != 0 ||
                (data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                self->animation = 5;
                self->subPhase = 3;
            }
            MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
            break;
        case 3:
            if (--data->extra.timer == 0 ||
                (data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                if ((self->velocity.y >> 7) != 0)
                    self->velocity.y = -(self->velocity.y >> 2);
                else
                    self->velocity.y = -self->velocity.y;
                self->animation = 6;
                data->status &= ~NORIEIBI_ATTACKING;
                self->velocity.z = -128;
                self->subPhase++;
            }
            MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
            break;
        case 4:
            MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
            if (self->animationStatus != 0) {
                self->animation = 0;
            }
            result = 0;
            if (self->velocity.y > 0) {
                result = self->position.components.y.parts.units >= data->homeY;
            } else if (self->position.components.y.parts.units <= data->homeY) {
                result = 1;
            }
            if (result != 0) {
                self->position.components.y.parts.units = data->homeY;
                self->rotation.pitch = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F075C */
void Norieibi_Variant1_Flop(Actor *self)
{
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        data->status = 0;
        self->phase = 1;
        self->animation = 1;
        data->animationFrame = 0;
        self->velocity.x = 0;
        self->velocity.z = -64;
        self->acceleration.y = 128;
        self->velocity.y = (NEXT_RANDOM2() & 0xff) | (uint16_t)-512;
        self->airborne = 1;
    }
    if ((data->wallHits & 4) != 0) {
        self->velocity.y = (NEXT_RANDOM2() & 0xff) | (uint16_t)-512;
        if ((NEXT_RANDOM2() & 1) != 0) {
            self->rotation.heading += 128;
        } else {
            self->rotation.heading -= 128;
        }
        if ((NEXT_RANDOM2() & 1) != 0) {
            self->velocity.z = -self->velocity.z;
        }
        PlaySoundAt(SOUND_SMALL_NORIEIBI_FLOP, &self->position.coordinates);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, (int)self->velocity.y, 0);
    self->velocity.y += self->acceleration.y;
}

/* 0x800EF720 */
void Norieibi_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    NorieibiData *data;
    EntityStats *stats;
    Model *explosion;
    int speed;

    self->tint = ENTITY_TINT_FLASH;
    data = NORIEIBI_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)g_playerUnderwater != 1) {
            if ((signed char)self->airborne == 0) {
                self->velocity.x = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
            }
        } else {
            speed = self->velocity.y;
            if (ABS(speed) > 64) {
                if (self->velocity.y < 0)
                    self->velocity.y = -64;
                else
                    self->velocity.y = 64;
            }
            self->animation = 8;
        }
        data->extra.timer = 20;
        CountEnemyDefeat();
        Norieibi_CountDownSiblings(self);
    }
    if ((data->extra.timer & 3) != 0) {
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = 1;
        }
    }
    if ((signed char)g_playerUnderwater == 1 && (g_frameCounter & 0xf) == 0)
        PlaySoundAt(SOUND_NORIEIBI_DEFEAT_UNDERWATER, &self->position.coordinates);
    if ((data->extra.timer & 1) != 0)
        self->tint = 0x4214;
    if (data->extra.timer < 5)
        data->status |= NORIEIBI_NO_LOCK_ON;
    if (--data->extra.timer == 0) {
        ClearCollisionLinksForOwner(self);
        stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal(self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((signed char)self->airborne != 0)
        self->velocity.y += self->acceleration.y;
    Norieibi_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && (signed char)self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F08E8 */
void Norieibi_Variant1_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    NorieibiVariant1Data *data;
    EntityStats *stats;
    Model *explosion;
    int speed;

    self->tint = ENTITY_TINT_FLASH;
    data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)g_playerUnderwater != 1) {
            if ((signed char)self->airborne == 0) {
                self->velocity.x = 0;
                self->velocity.y = 0;
                self->velocity.z = 0;
            }
        } else {
            speed = self->velocity.y;
            if (ABS(speed) > 64) {
                if (self->velocity.y < 0)
                    self->velocity.y = -64;
                else
                    self->velocity.y = 64;
            }
            self->animation = 8;
        }
        data->extra.timer = 20;
        CountEnemyDefeat();
        Norieibi_CountDownAndNumberSiblings(self);
    }
    if ((data->extra.timer & 3) != 0) {
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 0x30;
            explosion->spawn.values.spawnValue2 = 1;
        }
    }
    if ((data->extra.timer & 1) != 0)
        self->tint = 0x4214;
    if (data->extra.timer < 5)
        data->status |= NORIEIBI_NO_LOCK_ON;
    if (--data->extra.timer == 0) {
        ClearCollisionLinksForOwner(self);
        stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal(self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((signed char)self->airborne != 0)
        self->velocity.y += self->acceleration.y;
    Norieibi_Variant1_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && (signed char)self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F0B5C */
uint32_t Norieibi_Variant1_TakeDamage(Actor *self)
{
    int lifeLost;
    int died;
    uint32_t damage;
    damage = NORIEIBI_VARIANT_1_DATA(self)->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((NORIEIBI_VARIANT_1_DATA(self)->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            lifeLost = damage;
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            ENTITY_START_STATE(self, 3);
            return 0xffffffff;
        }
        return 1;
    }
    return 0;
}

/* 0x800EFA80 */
uint32_t Norieibi_MoveWithCollision(Actor *self)
{
    NorieibiData *data = NORIEIBI_DATA(self);
    int collision;
    data->wallHits = 0;
    collision = TestEntityMapCollision((EntityBody *)self);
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

/* 0x800EEA14 */
void Norieibi_TurnAway(Actor *self)
{
    int turnLeft;
    uint32_t seed;
    uint32_t turnOffset;
    NorieibiData *data = NORIEIBI_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = -128;
        seed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = seed;
        turnOffset = (seed & 0x3ff) + ANGLE_135;
        data->goalHeading = self->rotation.heading + turnOffset & ANGLE_MASK;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->goalHeading, 16);
    if (turnLeft == 0) {
        self->rotation.heading = data->goalHeading;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0, (int)self->velocity.z);
}

/* 0x800EEAF0 */
void Norieibi_CircleThenAttack(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityPosition *position;
    short value;
    int result;
    int headingDelta;
    int turnResult;
    int distance;
    int rise;
    Model *spawnedModel;
    SceneObject *spawnedObject;
    uint32_t headingToPlayer;
    NorieibiData *data = NORIEIBI_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 4;
            self->animation = 0;
            data->animationFrame = 0;
            ACTOR_DATA(self)->velocity.xy = 0;
            self->velocity.z = ((signed char)self->spawn.settings.spawnSetting2 << 5) - 512;
            data->extra.timer = (signed char)self->spawn.settings.spawnSetting2 << 5;
            self->phase = 1;
        case 1:
            if ((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                result = -512;
            } else {
                distance = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
                if (distance > 1152) {
                    result = -64;
                } else {
                    result = distance < 896 ? 64 : 0;
                }
            }
            headingDelta =
                GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_90 + result;
            TurnEntityToward(self, headingDelta, 64);
            MoveEntityLocal(self, 0, 0, self->velocity.z);
            if (--data->extra.timer == 0) {
                if ((signed char)self->spawn.settings.spawnSetting == 0 && (NEXT_RANDOM2() & 3) != 0) {
                    data->goalHeading = 1;
                    data->extra.timer = 48;
                    self->velocity.z = -768;
                    ENTITY_START_PHASE(self, 4);
                } else {
                    ENTITY_START_PHASE(self, 3);
                }
            }
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 3:
            switch (self->subPhase) {
                case 0:
                    position = &self->position.coordinates;
                    PlaySoundAt(SOUND_NORIEIBI_DASH, position);
                    self->animation = 4;
                    data->extra.timer = 24;
                    self->velocity.z = -768;
                    data->status |= NORIEIBI_LUNGING | NORIEIBI_ATTACKING;
                    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, position);
                    self->headPitchData.targetHeading = headingToPlayer - 64;
                    result = GetDistanceXZ(&g_player.position.coordinates, position);
                    result /= self->velocity.z >> 4;
                    if (result != 0) {
                        rise = (self->position.components.y.parts.units - g_player.position.components.y.parts.units +
                                128) /
                               result;
                        self->velocity.y = rise << 4;
                        value = rise << 4;
                        if (ABS(value) > 128) {
                            if (self->velocity.y > 0)
                                self->velocity.y = 128;
                            else
                                self->velocity.y = -128;
                        }
                    } else {
                        self->velocity.y = 0;
                    }
                    ++self->subPhase;
                case 1:
                    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                        self->animation = 5;
                        ++self->subPhase;
                    }
                case 2:
                    result = TurnEntityToward(self, self->headPitchData.targetHeading, 256);
                    if (result == 0) {
                        self->animation = 5;
                        self->subPhase = 3;
                    }
                    MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
                    return;
                case 3:
                    if (--data->extra.timer == 0) {
                        if ((self->velocity.y >> 7) != 0) {
                            self->velocity.y = -(self->velocity.y >> 2);
                        } else {
                            self->velocity.y = -self->velocity.y;
                        }
                        self->animation = 6;
                        ++self->subPhase;
                    }
                    MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
                    return;
                case 4:
                    self->velocity.z += 12;
                    if (self->velocity.z > -512) {
                        self->velocity.z = -512;
                    }
                    MoveEntityLocal(self, 0, self->velocity.y, self->velocity.z);
                    if (self->animationStatus != 0) {
                        self->animation = 0;
                    }
                    if ((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0) {
                        self->rotation.heading -= 128;
                    }
                    result = 0;
                    if (self->velocity.y > 0) {
                        result = self->position.components.y.parts.units >= data->homeY;
                    } else if (self->position.components.y.parts.units <= data->homeY) {
                        result = 1;
                    }
                    if (result != 0) {
                        data->status &= ~(NORIEIBI_LUNGING | NORIEIBI_ATTACKING);
                        data->extra.timer = ((signed char)self->spawn.settings.spawnSetting + 1) * 40;
                        self->position.components.y.parts.units = data->homeY;
                        self->velocity.z = ((signed char)self->spawn.settings.spawnSetting2 << 5) - 512;
                        self->rotation.pitch = 0;
                        ENTITY_START_PHASE(self, 1);
                        return;
                    }
            }
            break;
        case 4:
            switch (self->subPhase) {
                case 0:
                    turnResult = TurnEntityToward(
                        self, GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates) + ANGLE_180,
                        64);
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    if (data->extra.timer != 0) {
                        --data->extra.timer;
                    }
                    if (data->extra.timer == 0 ||
                        ((data->wallHits & (NORIEIBI_CONTACT_WALL_X | NORIEIBI_CONTACT_WALL_Z)) != 0 &&
                         turnResult == 0)) {
                        data->extra.timer = 12;
                        ++self->subPhase;
                        return;
                    }
                    break;
                case 1:
                    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward(self, headingToPlayer + ANGLE_270, 64);
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    if (data->extra.timer != 0) {
                        --data->extra.timer;
                    }
                    if (data->extra.timer == 0) {
                        data->extra.timer = 48;
                        ++self->subPhase;
                        return;
                    }
                    break;
                case 2:
                    headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    headingDelta = TurnEntityToward(self, headingToPlayer, 64);
                    if (headingDelta <= 0) {
                        ++self->subPhase;
                        self->animation = 2;
                    } else {
                        if (--data->extra.timer == 0) {
                            if (data->goalHeading != 0) {
                                --data->goalHeading;
                                data->extra.timer = 48;
                                self->subPhase = 0;
                            } else {
                                ENTITY_START_PHASE(self, 3);
                            }
                        }
                    }
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    return;
                case 3:
                    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                        spawnedObject = CreateStageObject();
                        if (spawnedObject != 0) {
                            PlaySoundAt(SOUND_NORIEIBI_FIRE_TORPEDO, &self->position.coordinates);
                            spawnedObject->flags = 3;
                            spawnedObject->type = 0x1e;
                            spawnedObject->spawnFlags |= 2;
                            spawnedObject->subtype = 0;
                            spawnedObject->variant = 0;
                            spawnedObject->position.components.x.parts.units = self->position.components.x.parts.units;
                            spawnedObject->position.components.y.parts.units = self->position.components.y.parts.units;
                            spawnedObject->position.components.z.parts.units = self->position.components.z.parts.units;
                            spawnedObject->rotation.pitch = 0;
                            spawnedObject->rotation.heading = self->rotation.heading;
                            spawnedObject->rotation.roll = 0;
                            spawnedObject->data.homingTorpedo.launcher = self;
                            spawnedModel = CreateStageModel();
                            if (spawnedModel != 0) {
                                spawnedModel->flags = 1;
                                spawnedModel->type = 0x48;
                                spawnedModel->subtype = 0;
                                spawnedModel->spawnFlags |= 6;
                                spawnedModel->variant = 0;
                                spawnedModel->position.components.x.parts.units =
                                    self->position.components.x.parts.units;
                                spawnedModel->position.components.y.parts.units =
                                    self->position.components.y.parts.units;
                                spawnedModel->position.components.z.parts.units =
                                    self->position.components.z.parts.units;
                                spawnedModel->rotation.pitch = 0;
                                spawnedModel->rotation.heading = self->rotation.heading;
                                spawnedModel->rotation.roll = 0;
                                spawnedModel->velocity.z = 128;
                                spawnedModel->spawn.settings.spawnSetting = 0xf;
                                spawnedModel->spawn.settings.spawnSetting2 = (NEXT_RANDOM2() & 0xf) + 0x10;
                                spawnedModel->spawn.settings.spawnSetting3 = 7;
                            }
                            spawnedModel = CreateStageModel();
                            if (spawnedModel != 0) {
                                spawnedModel->flags = 1;
                                spawnedModel->type = 0x48;
                                spawnedModel->subtype = 0;
                                spawnedModel->spawnFlags |= 6;
                                spawnedModel->variant = 0;
                                spawnedModel->position.components.x.parts.units =
                                    self->position.components.x.parts.units;
                                spawnedModel->position.components.y.parts.units =
                                    self->position.components.y.parts.units;
                                spawnedModel->position.components.z.parts.units =
                                    self->position.components.z.parts.units;
                                spawnedModel->rotation.pitch = 0;
                                spawnedModel->rotation.heading = self->rotation.heading;
                                spawnedModel->rotation.roll = 0;
                                spawnedModel->velocity.z = 128;
                                spawnedModel->spawn.settings.spawnSetting = 0x17;
                                spawnedModel->spawn.settings.spawnSetting2 = (NEXT_RANDOM2() & 0xf) + 0x10;
                                spawnedModel->spawn.settings.spawnSetting3 = 7;
                            }
                            self->velocity.z = 512;
                            ++self->subPhase;
                            return;
                        }
                        ENTITY_START_PHASE(self, 3);
                        return;
                    }
                    break;
                case 4:
                    self->velocity.z -= 16;
                    if (self->velocity.z < 0) {
                        self->velocity.z = 0;
                        self->animation = 3;
                        ++self->subPhase;
                    }
                    MoveEntityLocal(self, 0, 0, self->velocity.z);
                    return;
                case 5:
                    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                        data->extra.timer = ((signed char)self->spawn.settings.spawnSetting + 1) * 40;
                        self->position.components.y.parts.units = data->homeY;
                        self->velocity.z = ((signed char)self->spawn.settings.spawnSetting2 << 5) - 512;
                        self->rotation.pitch = 0;
                        ENTITY_START_PHASE(self, 1);
                    }
            }
    }
}

/* 0x800F0184 */
void Norieibi_Variant1_TurnAway(Actor *self)
{
    int turnLeft;
    uint32_t seed;
    uint32_t turnOffset;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = -128;
        seed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = seed;
        turnOffset = (seed & 0x3ff) + ANGLE_135;
        data->goalHeading = self->rotation.heading + turnOffset & ANGLE_MASK;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->goalHeading, 16);
    if (turnLeft == 0) {
        self->rotation.heading = data->goalHeading;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0, (int)self->velocity.z);
}
