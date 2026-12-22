#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "main_flow_functions.h"
#include "mammoo.h"
#include "menu_data.h"
#include "midosu.h"
#include "midosu_actions.h"
#include "midosu_collision.h"
#include "midosu_state_steps.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_data.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800FC448 */
CollisionShape g_midosuUnderwaterCollisionShape = { -128, 128, -192, 192, -128, 128 };

/* 0x800FC454 */
CollisionShape g_midosuOnFloorCollisionShape = { -128, 128, -384, 0, -128, 128 };

/* 0x800FC4C8 */
CollisionShape g_midosuVariant1CollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800FC508 */
CollisionShape g_midosuVariant2CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800EDB68 */
void Midosu_SetScale(Actor *self)
{
    self->scale.x = 72;
    self->scale.y = 72;
    self->scale.z = 72;
}

/* 0x800ED9B8 */
void Midosu_HoverFacingPlayer(Actor *self)
{
    MidosuData *data = MIDOSU_DATA(self);
    uint32_t hitResult;
    uint32_t playerHeading;
    self->tint = ENTITY_TINT_NORMAL;
    hitResult = Midosu_CheckHit(self);
    if (self->phase == 0) {
        data->hoverTimer = 768;
        self->acceleration.y = 1;
        self->velocity.y = 0;
        self->phase = 1;
    }
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, (uint32_t)playerHeading, 64);
    if ((self->velocity.y < 0 ? -self->velocity.y : self->velocity.y) > 4) {
        self->acceleration.y = -self->acceleration.y;
    }
    self->velocity.y += self->acceleration.y;
    self->position.components.y.parts.units -= self->velocity.y;
    data->hoverTimer--;
    if ((0 < (int)hitResult) || (data->hoverTimer == 0)) {
        ENTITY_START_STATE(self, 2);
    }
    WriteOriginalStackAfterMidosuHit(hitResult); /* original stack */
    Midosu_MoveWithCollision(self);
    ORIGINAL_STACK(0x1F800370) = OriginalActorAddress(self) + 0x14C; /* original stack */
}

/* 0x800ED884 */
void Midosu_InitFacingPlayer(Actor *self)
{
    uint8_t modelVariant;
    MidosuData *data = (MidosuData *)&self->data;
    self->flags |= ENTITY_VISIBLE;
    switch (self->statsRow) {
        case 0:
            modelVariant = 0;
            break;
        case 1:
            modelVariant = 1;
            break;
        case 2:
            modelVariant = 1;
            break;
    }
    ORIGINAL_STACK(0x1F800368) = OriginalActorAddress(self) + 0x14C; /* original stack */
    ORIGINAL_STACK(0x1F800370) = ORIGINAL_EVENT_SCENE_ADDRESS; /* original stack */
    ORIGINAL_STACK(0x1F800374) = 0x8003DFD4; /* original stack */
    if (AttachEntityModelVariant(self, &modelVariant) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    self->rotation.roll = 0;
    self->maxLife = 0;
    self->life = 0;
    self->collisionShape = &g_midosuVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hitData.hit.x = self->position.components.x.parts.units;
    data->hitData.hit.z = self->position.components.z.parts.units;
    data->hitData.hit.flags = 0;
    SetPrimaryMotionModeBits(self, 1, 1);
    ENTITY_START_STATE(self, 1);
    Midosu_SetScale(self);
}

/* 0x800ED008 */
void Midosu_CountDownSiblings(Actor *unusedCaller)
{
    Actor *actor;
    int i;
    for (i = 0; i != 24; ++i) {
        actor = &g_actors[i];
        if ((actor->flags & 3U) != 0 && actor->type == 0x76) {
            --actor->spawn.settings.spawnSetting;
        }
    }
}

/* 0x800EB370 */
void Midosu_Init(Actor *self)
{
    MidosuData *data;
    EntityStats *stats;
    int life;
    signed char siblingIndex;
    uint8_t variant;
    data = (MidosuData *)&self->data;
    switch (self->statsRow) {
        case 0:
            variant = 0;
            break;
        case 1:
            variant = 1;
            break;
        case 2:
            variant = 1;
            break;
    }
    self->statsRow = variant;
    ORIGINAL_STACK(0x1F800368) = ORIGINAL_EVENT_SCENE_ADDRESS; /* original stack */
    if (AttachEntityModelVariant(self, &variant) == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = g_entityStats[self->type];
    life = (uint16_t)stats[self->statsRow].life << 4;
    self->maxLife = life;
    self->life = life;
    if ((signed char)g_playerUnderwater == 1) {
        self->animation = 0;
        SetPrimaryMotionModeBits(self, 1, 1);
        self->collisionShape = &g_midosuUnderwaterCollisionShape;
        ENTITY_START_STATE(self, 1);
    } else {
        self->animation = 8;
        AS_ORIGINAL_STACK_WRITER(WRITER_MIDOSU_FLOOR, self->position.components.y.parts.units = GetEntityFloorHeight(self)); /* original stack */
        self->collisionShape = &g_midosuOnFloorCollisionShape;
        ENTITY_START_STATE(self, 3);
    }
    self->previousAnimation = ANIMATION_NONE;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hitData.hit.x = self->position.components.x.parts.units;
    data->hitData.hit.z = self->position.components.z.parts.units;
    data->hitData.hit.flags = 0;
    data->startHeight = self->position.components.y.parts.units;
    data->animationFrame = 0;
    data->glow = 32;
    MarkEntityCell(self->index, 0);
    ResetScale(self);
    self->moveHeading = self->position.components.x.parts.units;
    self->headPitchData.startZ = self->position.components.z.parts.units;
    siblingIndex = self->spawn.settings.spawnSetting2;
    switch (siblingIndex) {
        case 0:
            break;
        case 1:
            ShowTopLifeGauge((struct EntityBody *)self, 1, 4, 0x66ff);
            break;
        case 2:
            ShowTopLifeGauge((struct EntityBody *)self, 1, 4, 0xff0066);
            break;
        case 3:
            ShowTopLifeGauge((struct EntityBody *)self, 1, 4, MIDOSU_GAUGE_COLOR);
            break;
    }
}

/* 0x800EE14C */
/* The final state and step wait without changing the actor. */
void Midosu_Variant2_PulseGlowOnCue2(Actor *self, EventScene *scene)
{
    int attached;
    MidosuData *data = (MidosuData *)&self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelVariant(self, &self->variant);
            if (attached == 0) {
                RemoveActor(self);
            } else {
                self->collisionShape = &g_midosuVariant2CollisionShape;
                ZeroWordRange(&self->data, &self->data.words[7]);
                ENTITY_START_STATE(self, 1);
                self->animation = 8;
                self->previousAnimation = ANIMATION_NONE;
                data->hitData.bytes.flags &= ~MIDOSU_HOLD_ANIMATION;
            }
            return;
        case 1:
            if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if (scene->cue == 2) {
                data->moveEvents = 32;
                ENTITY_START_STATE(self, 3);
                return;
            }
            break;
        case 3:
            switch (self->step) {
                case 0:
                    if (++data->moveEvents > 62) {
                        data->moveEvents = 62;
                        self->step = 1;
                    }
                    break;
                case 1:
                    if (--data->moveEvents < 32) {
                        data->moveEvents = 32;
                        self->step = 2;
                    }
                    break;
                case 2:
                    break;
            }
            self->tint = data->moveEvents >> 1 | 0x4200;
            if (scene->cue == 3) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            break;
    }
}

/* 0x800EDB7C */
uint32_t Midosu_CheckHit(Actor *self)
{
    if ((MIDOSU_DATA(self)->hitData.hit.flags & (HIT_TOUCH | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        return 1;
    }
    return 0;
}

/* 0x800EB5A8 */
void Midosu_RunSwimSteps(Actor *self)
{
    int damageResult;
    MidosuData *data = MIDOSU_DATA(self);
    self->tint = data->glow >> 1 | 0x4200;
    if ((data->behaviorFlags & MIDOSU_IGNORES_HITS) == 0) {
        ORIGINAL_STACK(0x1F800378) = OriginalActorAddress(self); /* original stack */
        damageResult = Midosu_ApplyDamage(self);
        if (damageResult > 0) {
            if (self->step == 0) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
        } else if (damageResult < 0) {
            ENTITY_START_STATE(self, 4);
            Midosu_DieAndDropPickups(self);
            return;
        }
    }
    g_midosuSwimSteps[self->step](self);
    Midosu_MoveWithCollisionAndBody(self);
    if (((data->status & 3) != 0) && ((data->behaviorFlags & MIDOSU_IGNORES_WALLS) == 0)) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDCF8 */
uint32_t Midosu_Variant1_BounceOffWalls(Actor *self)
{
    MidosuData *data;
    uint32_t collision;
    int reflected;
    collision = self->entityCollision;
    data = MIDOSU_DATA(self);
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->moveEvents |= 1;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->moveEvents |= 2;
        }
        if ((data->wallBehavior & 0x40) != 0) {
            reflected = ReflectAnglesOnCollision(&self->rotation, collision);
        } else {
            reflected = collision & (COLLISION_FLOOR | COLLISION_CEILING);
        }
        if (reflected != 0) {
            data->moveEvents |= 4;
        }
    }
    return 0;
}

/* 0x800ED478 */
uint32_t Midosu_ApplyDamage(Actor *self)
{
    uint32_t hit;
    int damage;
    MidosuData *data = MIDOSU_DATA(self);
    hit = data->hitData.hit.flags;
    if ((hit & HIT_DAMAGE) != 0) {
        damage = 0;
        if ((data->behaviorFlags & MIDOSU_ARMORED) == 0) {
            if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
                self->tint = ENTITY_TINT_FLASH;
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                damage = hit & HIT_DAMAGE;
            }
        } else {
            if ((hit & HIT_HEAVY) != 0) {
                self->tint = ENTITY_TINT_FLASH;
                PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
                damage = hit & HIT_DAMAGE;
            }
        }
        if (AddEntityLife(self, -damage) != 0) {
            return 0xffffffff;
        }
    }
    if ((hit & HIT_TOUCH) != 0) {
        data->behaviorFlags |= 4;
    }
    return 0;
}

/* 0x800EBFE4 */
void Midosu_RunLastSurvivorSteps(Actor *self)
{
    int damageResult;
    MidosuData *data = MIDOSU_DATA(self);
    uint16_t *tint = &self->tint;
    *tint = data->glow >> 1 | 0x4200;
    if ((data->behaviorFlags & MIDOSU_IGNORES_HITS) == 0) {
        ORIGINAL_STACK(0x1F800378) = OriginalActorAddress(self); /* original stack */
        damageResult = Midosu_ApplyDamage(self);
        if (damageResult < 0) {
            ENTITY_START_STATE(self, 4);
            Midosu_DieAndDropPickups(self);
            return;
        }
    }
    g_midosuLastSurvivorSteps[self->step](self);
    Midosu_MoveWithCollisionAndBody(self);
    if (((data->status & 3) != 0) && ((data->behaviorFlags & MIDOSU_IGNORES_WALLS) == 0)) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EB98C */
void Midosu_LungeAtPlayer(Actor *self)
{
    uint32_t playerHeading;
    MidosuData *data = MIDOSU_DATA(self);
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0x28;
            self->animation = 2;
            data->animationFrame = 0;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 0;
            self->phase++;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->velocity.z = -512;
                self->animation = 3;
                self->phase++;
                data->timer = 64;
            }
            playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (uint32_t)playerHeading, 64);
            return;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            if ((data->timer == 0) || ((data->status & 3) != 0)) {
                if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 4;
                    self->phase++;
                }
            } else {
                data->timer--;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800EBB00 */
void Midosu_FireShot(Actor *self)
{
    uint8_t currentPhase;
    uint8_t glow;
    SceneObject *shot;
    MidosuData *data = MIDOSU_DATA(self);
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->behaviorFlags = 0;
            self->animation = 1;
            data->animationFrame = 0;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 0;
            self->phase = 1;
        case 1:
            if (++data->glow > 62) {
                data->glow = 62;
            }
            if ((signed char)self->animationPose == 10) {
                shot = CreateStageObject();
                if (shot != 0) {
                    PlaySoundAt(SOUND_MIDOSU_SHOT, &self->position.coordinates);
                    shot->flags = 1;
                    shot->type = 0x23;
                    shot->spawnFlags |= 2;
                    shot->variant = 0;
                    shot->position = self->position;
                    shot->velocity.x = 0;
                    shot->velocity.z = -256;
                    if (self->statsRow == 1) {
                        shot->velocity.y = -512;
                    } else {
                        shot->velocity.y = -1024;
                    }
                    shot->acceleration.y = 32;
                    shot->rotation.pitch = 0;
                    shot->rotation.heading = self->rotation.heading;
                    shot->rotation.roll = 0;
                    shot->spawn.values.spawnValue = 0x200;
                    shot->spawn.settings.spawnSetting3 = g_entityStats[self->type][self->statsRow].shotDamage;
                }
                self->phase = 2;
            }
            break;
        case 2:
            glow = data->glow - 1;
            data->glow = glow;
            if (glow < 32) {
                data->glow = 32;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            if (data->glow != 32) {
                return;
            }
            self->step = 0;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800EBCD8 */
void Midosu_CircleNumbedPlayer(Actor *self)
{
    uint32_t headingOffset;
    int distance;
    uint32_t heading;
    short position[3];
    MidosuData *data = MIDOSU_DATA(self);
    Player *player = &g_player;
    if (self->phase == 0) {
        data->behaviorFlags = 0;
        self->animation = 0;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = -256;
        self->phase = 1;
    }
    self->acceleration.x =
        (short)(((int)*(rcossin_tbl + (self->spawn.values.spawnValue2 & ANGLE_MASK) * 2 + 1) << 9) >> 12) +
        player->position.components.x.parts.units;
    self->acceleration.y = player->position.components.y.parts.units;
    self->acceleration.z =
        (short)(((int)*(rcossin_tbl + (self->spawn.values.spawnValue2 & ANGLE_MASK) * 2) << 9) >> 12) +
        player->position.components.z.parts.units;
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    ORIGINAL_STACK_PAIR(0x1F800370, ORIGINAL_STACK_HALVES(position[1], position[0]), OriginalActorAddress(self)); /* original stack */
    headingOffset = 0xfffffe00;
    if ((data->status & 3) == 0) {
        distance = GetDistanceXZShort(&self->acceleration.x, position);
        if (distance > 384) {
            headingOffset = 0xffffffc0;
        } else {
            headingOffset = (128 <= distance) - 1 & 0x40;
        }
    }
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, (uint32_t)heading, 64);
    heading = GetHeadingToShort(&self->acceleration.x, position);
    MovePositionAtHeading(&self->position.coordinates, (int)heading + ANGLE_90 + headingOffset, 0, 0,
                          (int)self->velocity.z);
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC494 */
void Midosu_SpinTowardPlayerAndCharge(Actor *self)
{
    uint32_t playerHeading;
    uint32_t heading;
    int headingDiff;
    uint32_t headingToPlayer;
    MidosuData *data = (MidosuData *)&self->data;
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0x18;
            self->animation = 2;
            data->animationFrame = 0;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 0;
            self->phase++;
        case 1:
            headingToPlayer = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            playerHeading = headingToPlayer & ANGLE_MASK;
            heading = self->rotation.heading & ANGLE_MASK;
            headingDiff = heading - playerHeading;
            if (headingDiff >= 0 ? (int)(heading - playerHeading) < 128 : (int)(playerHeading - heading) < 128) {
                if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->velocity.z = -768;
                    self->animation = 3;
                    self->phase++;
                    data->timer = 64;
                    data->behaviorFlags = (data->behaviorFlags | MIDOSU_ATTACKING) & ~MIDOSU_ARMORED;
                }
            } else {
                self->rotation.heading += 128;
            }
            if (++data->glow > 32) {
                data->glow = 32;
                return;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (data->timer == 0) {
                if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 4;
                    self->phase++;
                    return;
                }
            } else {
                data->timer--;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800ECACC */
void Midosu_WaitOnFloor(Actor *self)
{
    uint8_t currentPhase;
    int variant;
    uint32_t playerHeading;
    MidosuData *data = (MidosuData *)&self->data;
    Player *player = &g_player;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->behaviorFlags = 0;
            self->animation = 8;
            data->animationFrame = 0;
            variant = self->statsRow;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 0;
            switch (variant) {
                case 0:
                    data->timer = 48;
                    self->phase = 1;
                    break;
                case 1:
                case 2:
                    data->timer = (g_frameCounter & 0x1f) + 48;
                    data->behaviorFlags |= MIDOSU_ARMORED;
                    self->phase = 2;
                    break;
            }
            break;
        case 1:
            playerHeading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, (uint32_t)playerHeading, 64);
            break;
        case 2:
            self->rotation.heading += 128;
            break;
    }
    data->timer--;
    if (data->timer == 0) {
        data->behaviorFlags &= ~MIDOSU_ARMORED;
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED53C */
uint32_t Midosu_MoveWithCollisionAndBody(Actor *self)
{
    int result;
    uint32_t collision;
    MidosuData *data = MIDOSU_DATA(self);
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
        if ((data->behaviorFlags & 0x40) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->status |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->status |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->status |= 2;
            }
        }
    }
    QueueCollisionBody(self);
    return 0;
}

/* 0x800ED66C */
uint32_t Midosu_BounceOffWalls(Actor *self)
{
    uint32_t collision;
    int reflected;
    MidosuData *data = MIDOSU_DATA(self);
    collision = self->entityCollision;
    if (collision != 0) {
        if ((collision & ENTITY_CONTACT_Z) != 0) {
            data->status |= 1;
        }
        if ((collision & ENTITY_CONTACT_X) != 0) {
            data->status |= 2;
        }
        if ((data->behaviorFlags & 0x40) != 0) {
            reflected = ReflectAnglesOnCollision(&self->rotation, collision);
        } else {
            reflected = collision & (COLLISION_FLOOR | COLLISION_CEILING);
        }
        if (reflected != 0) {
            data->status |= 4;
        }
    }
    return 0;
}

/* 0x800EDAD0 */
void Midosu_Variant1_Explode(Actor *self)
{
    Model *explosion;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    self->tint = ENTITY_TINT_FLASH;
    explosion = CreateCommonModel();
    if (explosion != 0) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        explosion->spawnFlags |= 2;
        explosion->position.components.x.parts.units = self->position.components.x.parts.units;
        explosion->position.components.y.parts.units = self->position.components.y.parts.units;
        explosion->position.components.z.parts.units = self->position.components.z.parts.units;
        explosion->spawn.values.spawnValue = self->spawn.values.spawnValue;
        explosion->spawn.values.spawnValue2 = self->spawn.values.spawnValue2;
    }
    RemoveActor(self);
}

/* 0x800ED708 */
void UpdateMidosu_Variant1(Actor *self)
{
    MidosuData *data;
    EntityStats *stats;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    PartPosition *bodyPosition;
    data = (MidosuData *)&self->data;
    Midosu_Variant1_BounceOffWalls(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_midosuVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        g_originalStackWriter = WRITER_ACTOR_ANIMATION; /* original stack */
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        g_originalStackWriter = 0; /* original stack */
        stats = &g_entityStats[self->type][self->statsRow];
        bodyPosition = GetModelPartPosition(self, 0);
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        AddHitSphere(&bodyPosition->x, &data->hitData.hit, (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | 8,
                     stats->shotDamage | (HIT_ELECTRIC | HIT_BODY | HIT_NO_DANGER_WARNING));
        AS_ORIGINAL_STACK_WRITER(WRITER_ACTOR_SHADOW, AddShadow((struct EntityBody *)self, 80, 256, 0)); /* original stack */
    }
}

/* 0x800EBEC0 */
void Midosu_SpinAwayFromWall(Actor *self)
{
    uint32_t heading;
    EntityPosition home = {0}; /* original stack */
    MidosuData *data = (MidosuData *)&self->data;

    if (self->phase == 0) {
        data->behaviorFlags = 0x18;
        self->animation = 5;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 128;
        self->phase = 1;
        data->timer = 128;
        /* The first heading uses the stale position left on the stack. */
        READ_ORIGINAL_STACK_POSITION(home, 0x1F800370); /* original stack */
        if (FixingOriginalBugs()) { /* bug fix */
            home.x.parts.units = self->moveHeading;
            home.z.parts.units = self->headPitchData.startZ;
            heading = GetHeadingTo(&self->position.coordinates, &home);
        } else /* end of bug fix */
        heading = GetHeadingTo(&home, &self->position.coordinates);
        data->moveHeading = (short)heading;
    }
    home.x.parts.units = self->moveHeading;
    home.y.parts.units = 0;
    home.z.parts.units = self->headPitchData.startZ;
    MovePositionAtHeading(&self->position.coordinates, (int)data->moveHeading, 0, 0, (int)self->velocity.z);
    self->rotation.heading += 128;
    data->glow += data->pulseStep;
    if (data->pulseStep > 0) {
        if (data->glow > 32) {
            data->pulseStep = -data->pulseStep;
        }
    } else if (data->glow < 16) {
        data->pulseStep = -data->pulseStep;
    }
    data->timer--;
    if (data->timer == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC8EC */
void Midosu_SpinAwayFromWallFast(Actor *self)
{
    uint32_t heading;
    EntityPosition home = {0}; /* original stack */
    MidosuData *data = (MidosuData *)&self->data;

    if (self->phase == 0) {
        data->behaviorFlags = 0x18;
        self->animation = 5;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 256;
        self->phase = 1;
        data->timer = 128;
        /* The first heading uses the stale position left on the stack. */
        READ_ORIGINAL_STACK_POSITION(home, 0x1F800370); /* original stack */
        if (FixingOriginalBugs()) { /* bug fix */
            home.x.parts.units = self->moveHeading;
            home.z.parts.units = self->headPitchData.startZ;
            heading = GetHeadingTo(&self->position.coordinates, &home);
        } else /* end of bug fix */
        heading = GetHeadingTo(&home, &self->position.coordinates);
        data->moveHeading = (short)heading;
    }
    home.x.parts.units = self->moveHeading;
    home.y.parts.units = 0;
    home.z.parts.units = self->headPitchData.startZ;
    MovePositionAtHeading(&self->position.coordinates, (int)data->moveHeading, 0, 0, (int)self->velocity.z);
    self->rotation.heading += 128;
    data->glow += data->pulseStep;
    if (data->pulseStep > 0) {
        if (data->glow >= 31) {
            data->pulseStep = -data->pulseStep;
        }
    } else if (data->glow < 16) {
        data->pulseStep = -data->pulseStep;
    }
    data->timer--;
    if (data->timer == 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED064 */
int CountActiveActors(Actor *self)
{
    int count;
    int remaining;
    remaining = 24;
    count = 0;
    do {
        remaining--;
        if ((g_actors[remaining].flags & 3) != 0) {
            count++;
        }
    } while (remaining != 0);
    return count;
}

/* 0x800EBE64 */
void Midosu_Flinch(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MidosuData *data = MIDOSU_DATA(self);
    if (self->phase == 0) {
        data->behaviorFlags = 2;
        self->animation = 5;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        self->phase = 1;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ECFAC */
void Midosu_FlinchOnFloor(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MidosuData *data;

    data = (MidosuData *)&self->data;
    if (self->phase == 0) {
        data->behaviorFlags = 2;
        self->animation = 12;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = 0;
        self->phase = 1;
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EC660 */
void Midosu_FireShotBurst(Actor *self)
{
    MidosuData *data = (MidosuData *)&self->data;
    SceneObject *shot;
    EntityStats *stats;
    Player *player = &g_player;

    ORIGINAL_STACK(0x1F800378) = OriginalActorAddress(self); /* original stack */
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0;
            data->animationFrame = 0;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = 0;
            self->phase = 1;
            if (player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) {
                data->moveHeading = -ANGLE_90;
                data->timer = (NEXT_RANDOM2() & 3) + 3;
            } else {
                data->moveHeading = -ANGLE_90;
                data->timer = (NEXT_RANDOM2() & 3) + 3;
            }
        case 1:
            data->glow++;
            if (data->glow > 32) {
                self->animation = 1;
                data->glow = 32;
                self->phase = 2;
            }
            break;
        case 2:
            data->glow++;
            if (data->glow > 62) {
                data->glow = 62;
            }
            if ((signed char)self->animationPose == 10) {
                shot = CreateStageObject();
                if (shot != 0) {
                    PlaySoundAt(SOUND_MIDOSU_SHOT, &self->position.coordinates);
                    shot->flags = 1;
                    shot->type = 0x23;
                    shot->spawnFlags |= 2;
                    shot->variant = 0;
                    shot->position = self->position;
                    shot->velocity.x = 0;
                    shot->velocity.z = data->moveHeading;
                    if (self->statsRow == 1) {
                        shot->velocity.y = -512;
                    } else {
                        shot->velocity.y = -1024;
                    }
                    shot->acceleration.y = 32;
                    shot->rotation.pitch = 0;
                    shot->rotation.heading = self->rotation.heading;
                    shot->rotation.roll = 0;
                    shot->spawn.values.spawnValue = 0x100;
                    stats = g_entityStats[self->type];
                    shot->spawn.settings.spawnSetting3 = stats[self->statsRow].shotDamage;
                }
                self->phase = 3;
            }
            break;
        case 3:
            data->glow--;
            if (data->glow < 32) {
                data->glow = 32;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0 && data->glow == 32) {
                data->timer--;
                if (data->timer != 0) {
                    self->previousAnimation = ANIMATION_NONE;
                    self->phase = 2;
                } else {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                }
            }
            break;
    }
}

/* 0x800ECA14 */
void Midosu_RunFloorSteps(Actor *self)
{
    int damageResult;
    MidosuData *data = MIDOSU_DATA(self);
    self->tint = data->glow >> 1 | 0x4200;
    if ((data->behaviorFlags & MIDOSU_IGNORES_HITS) == 0) {
        damageResult = Midosu_ApplyDamage(self);
        if (damageResult > 0) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        } else if (damageResult < 0) {
            ENTITY_START_STATE(self, 4);
            Midosu_DieAndDropPickups(self);
            return;
        }
    }
    g_midosuFloorSteps[self->step](self);
    Midosu_MoveWithCollisionAndBody(self);
    ORIGINAL_STACK(0x1F800370) = OriginalActorAddress(self) + 0x14C; /* original stack */
}

/* 0x800EDD94 */
void UpdateMidosu_Variant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint16_t floorHeight;
    MidosuData *data = MIDOSU_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_midosuCutscenes[(signed char)self->spawn.settings.spawnSetting](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
        }
        ORIGINAL_STACK(0x1F800390) = OriginalActorAddress(self); /* original stack */
        ORIGINAL_STACK(0x1F800394) = OriginalActorAddress(self) + 0x14C; /* original stack */
        if ((self->animation != self->previousAnimation) ||
            ((data->hitData.bytes.flags & MIDOSU_HOLD_ANIMATION) != 0)) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)data->hitData.bytes.animationStartFrame);
            ORIGINAL_STACK(0x1F800398) = 0x8003F4D4; /* original stack */
        } else {
            StepPrimaryAnimation(self);
            ORIGINAL_STACK(0x1F800398) = 0x8003F780; /* original stack */
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800EB1A8 */
void UpdateMidosu(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MidosuData *data;
    int hitState;
    int damage;
    PartPosition *bodyPosition;
    int hitKind;
    int noLockOn;
    EntityStats *stats;
    data = (MidosuData *)&self->data;
    Midosu_BounceOffWalls(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    uint8_t state = self->state; /* original stack */
    g_midosuStates[self->state](self);
    if (state == 4) { /* original stack */
        extern uint32_t g_midosuDyingMove[2];
        if ((self->flags & ENTITY_ACTIVE) != 0) {
            ORIGINAL_STACK(0x1F800370) = g_midosuDyingMove[0];
            ORIGINAL_STACK(0x1F800374) = g_midosuDyingMove[1];
            ORIGINAL_STACK(0x1F800378) = OriginalActorAddress(self);
        } else {
            ORIGINAL_STACK(0x1F800370) = ORIGINAL_EVENT_SCENE_ADDRESS;
            ORIGINAL_STACK(0x1F800378) = 0;
        }
    } /* end of original stack */
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
            WriteOriginalStackAfterPoseDecode(0x1F800370, self, OriginalActorAddress(self) + 0x14C); /* original stack */
        } else {
            SetPrimaryAnimationFrame(self, (uint32_t)self->animation, (uint32_t)data->animationFrame);
        }
        UpdateAnimationRootTransform(self);
        hitState = (signed char)data->behaviorFlags;
        stats = &g_entityStats[self->type][self->statsRow];
        bodyPosition = GetModelPartPosition(self, 0);
        data->hitData.hit.flags = 0;
        data->hitData.hit.x = self->previousPosition.x.parts.units;
        data->hitData.hit.z = self->previousPosition.z.parts.units;
        hitKind = (hitState & MIDOSU_ARMORED) ? HIT_ARMOR : HIT_BODY;
        if ((hitState & MIDOSU_ATTACKING) != 0) {
            hitKind |= HIT_KNOCKDOWN;
            damage = stats->attackDamage;
        } else {
            damage = stats->contactDamage;
        }
        noLockOn = ((hitState & MIDOSU_NO_LOCK_ON) != 0) << 19;
        AddHitSphere(&bodyPosition->x, &data->hitData.hit,
                     ((uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu)) | 0x20,
                     hitKind | ((damage | HIT_ELECTRIC) & 0x00ffffffu));
        AS_ORIGINAL_STACK_WRITER(WRITER_MIDOSU_FLOOR, AddShadow((struct EntityBody *)self, 200, 256, 0)); /* original stack */
    }
}

/* 0x800ED0A4 */
void Midosu_DieAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MidosuData *data = MIDOSU_DATA(self);
    Model *spawned;
    int y;
    EntityStats *stats;
    int height;
    self->tint = ENTITY_TINT_FLASH;
    switch (self->phase) {
        case 0:
            self->phase = 1;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            if ((signed char)g_player.underwater != 1)
                self->animation = 13;
            else
                self->animation = 6;
            data->timer = 40;
            CountEnemyDefeat();
            Midosu_CountDownSiblings(self);
            if (self->variant != 0 && (signed char)self->spawn.settings.spawnSetting < 0) {
                spawned = CreateStageModel();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0x40;
                    spawned->spawnFlags |= 2;
                    spawned->subtype = 0;
                    spawned->variant = 1;
                    spawned->statsRow = 0;
                    spawned->rotation.roll = 0;
                    spawned->rotation.pitch = 0;
                    spawned->rotation.heading = 0;
                    spawned->position.components.x.value = self->position.components.x.value;
                    spawned->position.components.y.value = -0x100000;
                    spawned->position.components.z.value = self->position.components.z.value;
                    spawned->spawn.settings.spawnSetting = 1;
                    spawned->spawn.values.spawnValue2 = 0x3e9;
                }
            }
        case 1:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                if ((signed char)g_player.underwater != 1)
                    self->animation = 14;
                else
                    self->animation = 7;
                self->phase = 2;
            }
            break;
    }
    if (data->timer & 3) {
        spawned = CreateCommonModel();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 8;
            spawned->variant = 0;
            spawned->spawnFlags |= 2;
            spawned->position.components.x.parts.units =
                self->position.components.x.parts.units - (NEXT_RANDOM2() & 0xff) + 128;
            height = self->position.components.y.parts.units - ((NEXT_RANDOM2() >> 2) & 0xff);
            y = height + 128;
            if ((signed char)g_player.underwater == 0)
                y = height - 16;
            spawned->position.components.y.parts.units = y;
            spawned->position.components.z.parts.units =
                self->position.components.z.parts.units - ((NEXT_RANDOM2() >> 4) & 0xff) + 128;
            spawned->spawn.values.spawnValue = 0x30;
            spawned->spawn.values.spawnValue2 = 1;
        }
    }
    if ((signed char)g_player.underwater == 1 && (g_frameCounter & 0xf) == 0)
        PlaySoundAt(SOUND_MIDOSU_UNDERWATER_DEATH, &self->position.coordinates);
    if (data->timer & 1)
        self->tint = (uint16_t)((data->glow >> 1) | 0x4200);
    if (data->timer < 25)
        data->behaviorFlags |= MIDOSU_NO_LOCK_ON;
    if (--data->timer == 0) {
        if (g_currentStage == 0x44 && (signed char)self->spawn.settings.spawnSetting < 0)
            SetGameFlag(FLAG_MOTHER_ZONE_MIDOSU_DEFEATED);
        stats = &g_entityStats[self->type][self->statsRow];
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    uint32_t moveFromX = (uint32_t)self->position.components.x.value; /* original stack */
    uint32_t moveFromY = (uint32_t)self->position.components.y.value; /* original stack */
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    { /* original stack */
        extern uint32_t g_midosuDyingMove[2];
        g_midosuDyingMove[0] = (uint32_t)self->position.components.x.value - moveFromX;
        g_midosuDyingMove[1] = (uint32_t)self->position.components.y.value - moveFromY;
    } /* end of original stack */
    if ((signed char)self->airborne != 0)
        self->velocity.y += self->acceleration.y;
    Midosu_MoveWithCollisionAndBody(self);
    if ((signed char)self->wasAirborne != 0 && (signed char)self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800EC0B8 */
void Midosu_CirclePlayerAndSpawnHoverers(Actor *self)
{
    MidosuData *data = MIDOSU_DATA(self);
    Player *player = &g_player;
    Actor *child;
    int value;
    int heading;
    short position[3];
    switch (self->phase) {
        case 0:
            data->behaviorFlags = 0x10;
            self->animation = 0;
            data->animationFrame = 0;
            *(uint32_t *)&self->velocity = 0;
            self->velocity.z = -256;
            data->timer = 60;
            data->pulseStep = -1;
            self->phase = 1;
        case 1:
            self->spawn.values.spawnValue2 =
                (short)GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            self->phase = 2;
        case 2:
            if (player->velocity.z != 0) {
                self->phase = 3;
            }
            break;
        case 3:
            if (player->velocity.z == 0) {
                self->phase = 1;
            }
            break;
    }
    if ((self->animationPose & 0xf) == 0) {
        PlaySoundAt(SOUND_MIDOSU_SWIM, &self->position.coordinates);
    }
    self->acceleration.x = (*(rcossin_tbl + (self->spawn.values.spawnValue2 & ANGLE_MASK) * 2 + 1) * 0x200 >> 12) +
                           player->position.components.x.parts.units;
    self->acceleration.y = player->position.components.y.parts.units;
    self->acceleration.z = (rcossin_tbl[(self->spawn.values.spawnValue2 & ANGLE_MASK) * 2] * 0x200 >> 12) +
                           player->position.components.z.parts.units;
    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    ORIGINAL_STACK(0x1F800378) = ORIGINAL_STACK_HALVES(position[1], position[0]); /* original stack */
    if (data->moveHeading != 0) {
        data->moveHeading--;
        heading = GetHeadingToShort(&self->acceleration.x, position);
        MovePositionAtHeading(&self->position.coordinates, heading - ANGLE_90, 0, 0, self->velocity.z);
        ORIGINAL_STACK(0x1F800370) = (uint32_t)(int)self->velocity.z; /* original stack */
    } else if ((data->status & 3) != 0) {
        data->moveHeading = 128;
    } else {
        int distance = GetDistanceXZShort(&self->acceleration.x, position);
        if (distance > 640) {
            value = -128;
        } else {
            value = distance < 384 ? 128 : 0;
        }
        heading = GetHeadingToShort(&self->acceleration.x, position);
        MovePositionAtHeading(&self->position.coordinates, heading + ANGLE_90 + value, 0, 0, self->velocity.z);
        ORIGINAL_STACK(0x1F800370) = (uint32_t)(int)self->velocity.z; /* original stack */
    }
    self->rotation.heading += 128;
    data->glow += data->pulseStep;
    if (data->pulseStep > 0) {
        if (data->glow >= 31) {
            data->pulseStep = -data->pulseStep;
        }
    } else if (data->glow < 16) {
        data->pulseStep = -data->pulseStep;
    }
    if (data->timer == 0) {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            if (CountActiveActors(self) < 10 && (child = CreateActor()) != 0) {
                PlaySoundAt(SOUND_MIDOSU_SPAWN_HOVERER, &self->position.coordinates);
                child->flags = 1;
                child->type = 0x76;
                child->subtype = 1;
                child->variant = 0;
                child->statsRow = self->statsRow;
                child->spawnFlags |= 2;
                child->position.components.x.parts.units = self->position.components.x.parts.units;
                child->position.components.y.parts.units = self->position.components.y.parts.units + 128;
                child->position.components.z.parts.units = self->position.components.z.parts.units;
                child->spawn.values.spawnValue = g_entityStats[self->type][self->statsRow].stunDamage << 2;
                child->spawn.values.spawnValue2 = g_entityStats[self->type][self->statsRow].hitRadiusData.hitRadius;
            }
            value = NEXT_RANDOM2() & 7;
            if (value < 3) {
                self->step = 2;
            } else if (value < 6) {
                self->step = 1;
            } else {
                data->timer = 60;
                return;
            }
            ENTITY_RESET_PHASE(self);
        }
    } else {
        data->timer--;
    }
}

/* 0x800EDBC8 */
uint32_t Midosu_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    MidosuData *data = MIDOSU_DATA(self);
    data->moveEvents = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->moveEvents |= 1;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->moveEvents |= 2;
        }
        if ((data->wallBehavior & 0x40) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->moveEvents |= 4;
            }
        }
    } else {
        collision = FindAreaZone(&self->position.coordinates);
        if (collision != 0) {
            collision = CollideEntityWithAreaZone((struct EntityBody *)self, collision);
            if ((collision & COLLISION_WALL_X) != 0) {
                data->moveEvents |= 1;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->moveEvents |= 2;
            }
        }
    }
    QueueCollisionBody(self);
    return 0;
}

/* 0x800EB6A0 */
void Midosu_CirclePlayer(Actor *self)
{
    EntityPosition *position;
    int heading;
    int headingOffset;
    int distance;
    int value;
    uint32_t random;
    ShortVector here;
    MidosuData *data = MIDOSU_DATA(self);
    Player *player = &g_player;

    if (self->phase == 0) {
        data->behaviorFlags = 0;
        self->animation = 0;
        data->animationFrame = 0;
        *(int *)&self->velocity = 0;
        self->velocity.z = -128;
        data->timer = 60 - (NEXT_RANDOM2() & 0x1f);
        data->moveHeading = 0;
        self->phase = 1;
    }
    if ((self->animationPose & 0xf) == 0) {
        PlaySoundAt(SOUND_MIDOSU_SWIM, &self->position.coordinates);
    }
    position = &self->position.coordinates;
    self->acceleration.x =
        (*(rcossin_tbl + (*(short *)&self->spawn.settings.spawnSetting3 & 0xfff) * 2 + 1) * 0x400 >> 12) +
        player->position.components.x.parts.units;
    self->acceleration.y = player->position.components.y.parts.units;
    self->acceleration.z = (rcossin_tbl[(*(short *)&self->spawn.settings.spawnSetting3 & 0xfff) * 2] * 0x400 >> 12) +
                           player->position.components.z.parts.units;
    here.x = self->position.components.x.parts.units;
    here.y = self->position.components.y.parts.units;
    here.z = self->position.components.z.parts.units;
    ORIGINAL_STACK_PAIR(0x1F800370, ORIGINAL_STACK_HALVES(here.y, here.x), OriginalActorAddress(self)); /* original stack */
    heading = GetHeadingTo(&player->position.coordinates, position);
    TurnEntityToward((struct EntityBody *)self, heading, 64);
    if (data->moveHeading != 0) {
        data->moveHeading--;
        heading = GetHeadingToShort(&self->acceleration.x, &here.x);
        MovePositionAtHeading(position, heading - 1024, 0, 0, self->velocity.z);
    } else if ((data->status & 3) != 0) {
        data->moveHeading = 128;
    } else {
        distance = GetDistanceXZShort(&self->acceleration.x, &here.x);
        if (distance > 512) {
            value = -128;
        } else {
            value = (distance >= 384) - 1 & 0x80;
        }
        if (data->moveHeading < 0) {
            data->moveHeading = 0;
        } else {
            data->moveHeading -= 64;
        }
        heading = GetHeadingToShort(&self->acceleration.x, &here.x);
        headingOffset = value + 1024;
        MovePositionAtHeading(&self->position.coordinates, heading + headingOffset, 0, 0, self->velocity.z);
    }
    if (data->timer == 0) {
        if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            random = NEXT_RANDOM2();
            value = random & 7;
            if (value < 4) {
                self->step = 2;
            } else if (value < 6) {
                self->step = 1;
            } else {
                data->timer = 60 - (NEXT_RANDOM2() & 0x1f);
                return;
            }
            ENTITY_RESET_PHASE(self);
        }
    } else {
        data->timer--;
    }
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    if ((signed char)self->spawn.settings.spawnSetting == 0) {
        ENTITY_START_STATE(self, 2);
    }
}
