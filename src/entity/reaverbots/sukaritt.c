#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sukaritt.h"
#include "sukaritt_callbacks.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

void Sukaritt_FallAfterThrow(Actor *self);

/* 0x800F3054 */
void Sukaritt_KnockedFlying(Actor *self)
{
    uint32_t landed;
    SukarittData *data = (SukarittData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0x4b;
            self->tint = ENTITY_TINT_NORMAL;
            self->phase++;
            self->rotation.heading = data->savedHeading + ANGLE_180;
            self->animation = 5;
            self->velocity.x = 0;
            self->velocity.z = 76;
            self->velocity.y = -1749;
            self->acceleration.y = 583;
            return;
        case 1:
            landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading + ANGLE_180);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->phase++;
                self->animation = 6;
                self->velocity.z = 43;
                data->extra.timer = 6;
                return;
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->phase++;
                data->extra.timer = 5;
                return;
            }
            break;
        case 3:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                if (self->life < 0) {
                    ENTITY_START_STATE(self, 3);
                    return;
                }
                ENTITY_START_STATE(self, 0x401);
            }
    }
}

/* 0x800F223C */
void Sukaritt_Init(Actor *self)
{
    SukarittData *data = (SukarittData *)&self->data;
    EntityStats *stats;
    int life;
    int attached;
    uint8_t oldEngineFlags;
    attached = AttachEntityModelVariant(self, 0);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    oldEngineFlags = self->engineFlags;
    self->previousAnimation = ANIMATION_NONE;
    self->scale.x = 640;
    self->scale.y = 640;
    self->scale.z = 640;
    self->animation = 0;
    self->engineFlags = oldEngineFlags | ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_sukarittCollisionShape;
    self->extraCollisionShapes = g_sukarittExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F2D68 */
void Sukaritt_BounceOffWall(Actor *self)
{
    uint8_t phase;
    int stopped;
    SukarittData *data = SUKARITT_DATA(self);
    phase = self->phase;
    switch (phase) {
        case 0:
            data->status = 0;
            self->tint = ENTITY_TINT_NORMAL;
            self->phase++;
            self->animation = 2;
            data->extra.timer = 16;
            self->velocity.z = 800;
            self->acceleration.z = 100;
            ReflectAnglesOnCollision(&self->rotation, self->mapCollision);
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->phase++;
            }
            break;
        case 2:
            stopped = DecelerateToSpeedXZ(self, 0);
            if (stopped != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->velocity.x = 0;
                self->velocity.z = 0;
                self->acceleration.x = 0;
                self->acceleration.z = 0;
                data->sequenceStep = 0;
            }
            break;
        default:
            return;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
}

/* 0x800F2E7C */
void Sukaritt_GetBackUp(Actor *self)
{
    short verticalSpeed;
    SukarittData *data = SUKARITT_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x4b;
            self->tint = ENTITY_TINT_NORMAL;
            self->phase++;
            self->animation = 7;
            data->savedHeading = self->position.components.y.parts.units;
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->phase++;
                self->animation = 8;
                data->extra.timer = 8;
                return;
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->velocity.y = -819;
                self->acceleration.y = 163;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (self->velocity.y > 0 && ((SUKARITT_DATA(self)->contact & 4) != 0 || (signed char)self->onEntity != 0)) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->velocity.y = 0;
                return;
            }
            verticalSpeed = self->velocity.y + self->acceleration.y;
            self->velocity.y = verticalSpeed;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)verticalSpeed, 0);
    }
}

/* 0x800F24C8 */
void Sukaritt_Wander(Actor *self)
{
    SukarittData *data = SUKARITT_DATA(self);
    const EntityPosition *playerPosition;
    int modelBelow;
    int distance;
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        self->tint = ENTITY_TINT_NORMAL;
        data->sequenceStep = 0;
    }
    modelBelow = Sukaritt_FindHighestModelBelow(self);
    if (modelBelow != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    playerPosition = &g_player.position.coordinates;
    distance = GetDistanceXZ(&self->position.coordinates, playerPosition);
    if (distance < 1024 &&
        (int)self->position.components.y.parts.units - (int)playerPosition->y.parts.units + 32U < 64) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    Sukaritt_RunMoveSequence(self);
}

/* 0x800F31D8 */
uint32_t Sukaritt_FallAndBounce(Actor *self, uint32_t heading)
{
    if ((SUKARITT_DATA(self)->contact & 4) != 0 || (self->velocity.y > 0 && (signed char)self->onEntity != 0)) {
        self->velocity.y = (short)(-(int)self->velocity.y >> 1);
        self->velocity.z = self->velocity.z >> 1;
        self->rotation.pitch = 0;
        self->airborne = 1;
        return 1;
    }
    MovePositionAtHeading(&self->position.coordinates, heading, 0, (int)self->velocity.y, (int)self->velocity.z);
    self->velocity.y += self->acceleration.y;
    return 0;
}

/* 0x800F2FCC */
void Sukaritt_Fall(Actor *self)
{
    int landed;
    SukarittData *data = SUKARITT_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x4d;
            self->phase = 1;
            self->animation = 0;
            self->velocity.y = 0;
            self->acceleration.y = 64;
        case 1:
            landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading);
            if (landed != 0) {
                self->airborne = 0;
                self->velocity.y = 0;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F2328 */
void Sukaritt_Roam(Actor *self)
{
    uint32_t result;
    int value;
    signed char *pickup;
    SukarittData *data;
    pickup = (signed char *)&g_lastModel;
    value = 64;
    data = SUKARITT_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    do {
        if (*pickup != 0 && ((Model *)pickup)->type == 0 && (((Model *)pickup)->spawnFlags & 8U) == 0) {
            result = GetEntityDistance((struct EntityBody *)pickup, (struct EntityBody *)self);
            if (result < 60) {
                RemoveModel(pickup);
            }
        }
        pickup -= 204;
        value--;
    } while (value != 0);
    g_sukarittRoamSteps[self->step](self);
    if ((data->status & SUKARITT_IGNORES_HITS) == 0) {
        Sukaritt_TakeDamage(self);
    }
    value = Sukaritt_MoveWithCollision(self);
    if (value != 0) {
        if ((data->status & SUKARITT_NO_FALL) == 0) {
            self->step = 5;
            self->airborne = 1;
            ENTITY_RESET_PHASE(self);
        }
    } else if ((data->contact & (SUKARITT_CONTACT_WALL_X | SUKARITT_CONTACT_WALL_Z)) != 0 &&
               (data->status & SUKARITT_IGNORES_WALLS) == 0) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
    }
    result = TryPlayerLiftEntity(self, 0);
    if (result != 0) {
        ENTITY_START_STATE(self, 2);
        data->status |= 1;
        self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    }
}

/* 0x800F3490 */
void Sukaritt_Carried(Actor *self)
{
    uint32_t release;
    LongVector throwVelocity;
    Player *player = &g_player;
    SukarittData *data = SUKARITT_DATA(self);
    if (self->phase == 0) {
        data->status = 0x41;
        self->animation = 1;
        ENTITY_START_PHASE(self, 1);
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, 0, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwVelocity, 0, -256, -1024);
            self->animation = 5;
            self->velocity.x = 0;
            self->velocity.y = throwVelocity.y;
            self->velocity.z = throwVelocity.z;
            data->status = 0x50;
        } else {
            self->velocity.y = -512;
            self->velocity.z = -256;
            data->status = 0x40;
        }
        self->acceleration.y = 64;
        self->rotation.heading = player->rotation.heading + ANGLE_180;
        self->airborne = 1;
        self->life = 1;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 1;
        ENTITY_RESET_PHASE(self);
        Sukaritt_FallAfterThrow(self);
    }
}

/* 0x800F2734 */
void Sukaritt_TestMoveDirections(Actor *self, uint32_t heading)
{
    SukarittData *data = SUKARITT_DATA(self);
    int blockedSides;
    LongVector push;
    EntityPosition spot;
    EntityPosition *position;
    int row;
    int speed;
    int collidesWith;
    short escapeTurn;
    blockedSides = 0;
    row = self->variant * 8;
    speed = 1024 - GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    speed *= 16;
    if (speed > 320) {
        speed = 320;
    } else if (speed < -320) {
        speed = -320;
    }
    spot = self->position.coordinates;
    collidesWith = GetEntityCollisionGroup(self->index);
    position = &self->position.coordinates;
    MovePositionAtHeading(&spot, self->rotation.heading, g_sukarittLookSpots[row + 0], 0, g_sukarittLookSpots[row + 1]);
    if (TestLineMapCollision(&spot, position, self->collisionShape, collidesWith) < 0) {
        blockedSides |= 1;
    }
    spot = self->position.coordinates;
    MovePositionAtHeading(&spot, self->rotation.heading, g_sukarittLookSpots[row + 2], 0, g_sukarittLookSpots[row + 3]);
    if (TestLineMapCollision(&spot, position, self->collisionShape, collidesWith) < 0) {
        blockedSides |= 2;
    }
    spot = self->position.coordinates;
    MovePositionAtHeading(&spot, self->rotation.heading, g_sukarittLookSpots[row + 4], 0, g_sukarittLookSpots[row + 5]);
    if (TestLineMapCollision(&spot, position, self->collisionShape, collidesWith) < 0) {
        blockedSides |= 4;
    }
    spot = self->position.coordinates;
    MovePositionAtHeading(&spot, self->rotation.heading, g_sukarittLookSpots[row + 6], 0, g_sukarittLookSpots[row + 7]);
    if (TestLineMapCollision(&spot, position, self->collisionShape, collidesWith) < 0) {
        blockedSides |= 8;
    }
    if (blockedSides != 0 && (escapeTurn = g_sukarittEscapeTurns[blockedSides]) >= 0) {
        {
            short currentHeading = self->rotation.heading;
            heading = currentHeading + escapeTurn;
        }
        speed = -160;
    }
    RotateVectorY(&push, heading, 0, 0, speed);
    data->testX += push.x >> 16;
    data->testZ += push.z >> 16;
}

/* 0x800F3284 */
void Sukaritt_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SukarittData *data = SUKARITT_DATA(self);
    Model *deathEffect;
    self->tint = ENTITY_TINT_FLASH;
    if (self->step == 0) {
        self->step = 1;
        data->extra.timer = 20;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        deathEffect = CreateCommonModel();
        if (deathEffect != 0) {
            deathEffect->flags = 1;
            deathEffect->type = 8;
            deathEffect->variant = 0;
            deathEffect->spawnFlags |= 2;
            deathEffect->position.components.x.parts.units = self->position.components.x.parts.units;
            deathEffect->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            deathEffect->position.components.z.parts.units = self->position.components.z.parts.units;
            deathEffect->spawn.values.spawnValue = 0x30;
            deathEffect->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        DropPickups(&self->position.coordinates, (uint32_t)g_entityStats[self->type]->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, (int)self->velocity.x, (int)self->velocity.y, (int)self->velocity.z);
    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Sukaritt_MoveWithCollision(self);
    if (((signed char)self->wasAirborne != 0) && ((signed char)self->airborne == 0)) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800F2580 */
void Sukaritt_FollowPlayer(Actor *self)
{
    int oldHeading;
    uint32_t heading;
    SukarittData *data = (SukarittData *)&self->data;
    if (self->phase == 0) {
        data->status = 0;
        ENTITY_START_PHASE(self, 1);
        self->tint = ENTITY_TINT_NORMAL;
    }
    oldHeading = self->rotation.heading;
    heading = GetHeadingTo(&g_playerEntity.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, 16);
    data->startHeading += self->rotation.heading - oldHeading;
    Sukaritt_TestMoveDirections(self, heading);
    Sukaritt_RunMoveSequence(self);
    oldHeading = Sukaritt_FindHighestModelBelow(self);
    if (oldHeading != 0) {
        oldHeading--;
        data->modelBelow = oldHeading;
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        self->velocity.x = ((uint16_t)self->position.components.x.parts.units - (uint16_t)data->hit.x) * 16;
        self->velocity.z = ((uint16_t)self->position.components.z.parts.units - (uint16_t)data->hit.z) * 16;
    }
}

/* 0x800F2A14 */
void Sukaritt_ChasePickup(Actor *self)
{
    SukarittData *data = (SukarittData *)&self->data;
    Model *pickup;
    int heading;
    pickup = &g_models[data->modelBelow];
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->tint = ENTITY_TINT_NORMAL;
            self->animation = 2;
            self->phase++;
            self->acceleration.x = self->velocity.x >> 3;
            self->acceleration.z = self->velocity.z >> 3;
            PlaySoundAt(SOUND_SUKARITT_DASH, &self->position.coordinates);
        case 1:
            if (DecelerateToSpeedXZ(self, 0) != 0) {
                self->acceleration.x = 0;
                self->acceleration.z = -80;
                self->phase++;
            }
            self->position.components.x.value =
                (uint32_t)self->position.components.x.value + ((uint32_t)self->velocity.x << 12);
            self->position.components.z.value =
                (uint32_t)self->position.components.z.value + ((uint32_t)self->velocity.z << 12);
            data->extra.timer = 32;
            heading = GetHeadingTo(&pickup->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 128);
            return;
        case 2:
            AccelerateToSpeedXZ((EntityBody *)self, 800);
            heading = GetHeadingTo(&pickup->position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 128);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (--data->extra.timer == 0) {
                data->extra.timer = 32;
                heading -= self->rotation.heading;
                heading &= ANGLE_MASK;
                if (heading > 32 && heading < 4064) {
                    self->phase = 0;
                }
            }
            if ((signed char)pickup->flags == 0 || pickup->type != 0 || (pickup->spawnFlags & SPAWN_STAGE_TYPE) != 0 ||
                (signed char)pickup->airborne != 0) {
                self->phase++;
                data->extra.timer = 10;
                return;
            }
            break;
        case 3:
            AccelerateToSpeedXZ((EntityBody *)self, 800);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (--data->extra.timer == 0) {
                int modelBelow = Sukaritt_FindHighestModelBelow(self);
                if (modelBelow != 0) {
                    data->modelBelow = modelBelow - 1;
                    ENTITY_START_PHASE(self, 2);
                    data->extra.timer = 32;
                    return;
                }
                self->phase++;
                self->velocity.x = ((uint16_t)self->position.components.x.parts.units - (uint16_t)data->hit.x) * 16;
                self->velocity.z = ((uint16_t)self->position.components.z.parts.units - (uint16_t)data->hit.z) * 16;
                self->acceleration.x = self->velocity.x >> 3;
                self->acceleration.z = self->velocity.z >> 3;
                return;
            }
            break;
        case 4:
            if (DecelerateToSpeedXZ(self, 0) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->velocity.x = 0;
                self->velocity.z = 0;
                self->acceleration.x = 0;
                self->acceleration.z = 0;
                data->sequenceStep = 0;
            }
            self->position.components.x.value =
                (uint32_t)self->position.components.x.value + ((uint32_t)self->velocity.x << 12);
            self->position.components.z.value =
                (uint32_t)self->position.components.z.value + ((uint32_t)self->velocity.z << 12);
            break;
    }
}

/* 0x800F2044 */
void UpdateSukaritt(Actor *self)
{
    SukarittData *data;
    int modeFlags;
    EntityStats *stats;
    PartPosition *partPosition;
    uint32_t hitFlags;
    self->previousAnimation = self->animation;
    data = (SukarittData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_sukarittStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        modeFlags = (signed char)data->status;
        stats = g_entityStats[self->type];
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((modeFlags & 1U) == 0) {
            partPosition = GetModelPartPosition(self, 0);
            if ((modeFlags & SUKARITT_THROWN) == 0) {
                hitFlags = (modeFlags & 0x80) > 0;
                hitFlags = hitFlags << 19 | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY);
                AddHitSphere(&partPosition->x, &data->hit,
                             ((uint32_t)self->index << 24 | (hitFlags & 0x00ffffffu)) |
                                 (((uint32_t)stats->hitStrength << 9 | 0x8000u) & 0x1ffffu) |
                                 (uint32_t)(stats->stunDamage >> 2),
                             stats->contactDamage | HIT_ARMOR);
            } else {
                AddHitSphere(&partPosition->x, &data->hit,
                             ((uint32_t)self->index << 24 |
                              (((uint32_t)(stats->hitRadiusData.hitRadius >> 2) | 0x288000u) & 0x00ffffffu)),
                             (stats->shotDamage | HIT_FROM_PLAYER));
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((struct EntityBody *)self, 48, 352, 0);
        }
    }
    QueueCollisionBody(self);
}

/* 0x800F3434 */
void Sukaritt_RemoveActorState(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    RemoveActor(self);
}

extern ActorFunc g_sukarittCarriedSteps[];

/* 0x800F3454 */
void Sukaritt_RunCarriedSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_sukarittCarriedSteps, step)(self);
}

/* 0x800F35B0 */
void Sukaritt_FallAfterThrow(Actor *self)
{
    int landed;
    SukarittData *data = (SukarittData *)&self->data;
    if ((data->hit.flags & HIT_BODY) != 0 && (self->rotation.heading += ANGLE_180, self->life >= 0)) {
        self->life = 65535;
        data->status |= 1;
    }
    landed = Sukaritt_FallAndBounce(self, (int)self->rotation.heading + ANGLE_180);
    if (landed != 0) {
        if (self->subPhase == 0) {
            ++self->subPhase;
            self->animation = 6;
            self->airborne = 1;
            data->status &= ~SUKARITT_THROWN;
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
        } else {
            if (self->life >= 0) {
                ENTITY_START_STATE(self, 0x401);
            } else {
                ENTITY_START_STATE(self, 3);
            }
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    Sukaritt_MoveWithCollision(self);
}

/* 0x800F3790 */
uint32_t Sukaritt_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t collision;
    SukarittData *data = SUKARITT_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        collision = collision | self->entityCollision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & 0x300) != 0) {
            data->contact |= SUKARITT_CONTACT_WALL_X;
        }
        if ((collision & 0xc00) != 0) {
            data->contact |= SUKARITT_CONTACT_WALL_Z;
        }
        if ((data->status & SUKARITT_BOUNCES) != 0) {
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
                data->contact |= SUKARITT_CONTACT_WALL_X;
            }
            if ((collision & COLLISION_WALL_Z) != 0) {
                data->contact |= SUKARITT_CONTACT_WALL_Z;
            }
        }
    }
    result = GetEntityFloorHeight(self);
    if (self->airborne == 0 && self->onEntity == 0) {
        if (result - self->position.components.y.parts.units > 16) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = (short)result;
        return 0;
    }
    if ((data->status & SUKARITT_BOUNCES) == 0 && (collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        self->airborne = 0;
        self->position.components.y.parts.units = (short)result;
        data->contact |= 4;
    }
    return 0;
}

/* 0x800F2680 */
int Sukaritt_FindHighestModelBelow(Actor *self)
{
    int found;
    uint8_t *model;
    int i;
    int best;
    model = (uint8_t *)&g_models[63];
    i = 64;
    found = 0;
    best = -1;
    do {
        if ((signed char)((Model *)model)->flags != 0 && ((Model *)model)->type == 0 &&
            (((Model *)model)->spawnFlags & 8) == 0 && (signed char)((Model *)model)->airborne == 0) {
            if (best < (signed char)((Model *)model)->spawn.settings.spawnSetting2) {
                if (((Model *)model)->position.components.y.parts.units <= self->position.components.y.parts.units &&
                    ((Model *)model)->position.components.y.parts.units >=
                        self->position.components.y.parts.units - 32) {
                    best = (signed char)((Model *)model)->spawn.settings.spawnSetting2;
                    found = i;
                }
            }
        }
        model -= sizeof(Model);
        i--;
    } while (i != 0);
    return found;
}

/* 0x800F36A4 */
int Sukaritt_TakeDamage(Actor *self)
{
    uint32_t hit;
    int damage;
    int damageTaken;
    SukarittData *data = (SukarittData *)&self->data;
    hit = SUKARITT_DATA(self)->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        damageTaken = 0;
        if ((hit & (HIT_HEAVY | HIT_KNOCKDOWN)) != 0) {
            data->savedHeading = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            if ((signed char)self->airborne != 0) {
                self->step = 7;
            } else {
                self->step = 6;
            }
            ENTITY_RESET_PHASE(self);
            damageTaken = damage;
        }
        if ((hit & HIT_STRENGTH_RESULT) != 0) {
            data->savedHeading = data->hitHeading;
            if ((hit & 0x4000000) != 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            } else if ((hit & 0x2000000) != 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            damageTaken = damage;
        }
        if (AddEntityLife(self, -damageTaken) != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            return -1;
        }
    }
    return 0;
}

/* 0x800F395C */
void Sukaritt_RunMoveSequence(Actor *self)
{
    PaddedShortVector position;
    SukarittData *data;
    data = SUKARITT_DATA(self);
    if (self->variant == 0) {
        switch (data->sequenceStep) {
            case 0:
                self->animation = 0;
                data->sweepAngle = ANGLE_270;
                data->startHeading = self->rotation.heading + ANGLE_90;
                data->testX = self->position.components.x.parts.units;
                data->testZ = self->position.components.z.parts.units;
                data->extra.timer = 64;
                data->sequenceStep++;
            case 1:
                position.x = data->testX;
                position.z = data->testZ;
                MoveShortPositionAtHeading(&position.x, data->startHeading, 0, 0, -4000);
                MoveShortPositionAtHeading(&position.x, data->sweepAngle + (data->startHeading - ANGLE_90), 0, 0,
                                           -4000);
                data->sweepAngle += 64;
                if (--data->extra.timer == 0) {
                    data->extra.timer = 64;
                    data->sequenceStep++;
                    data->startHeading += ANGLE_180;
                    data->sweepAngle = ANGLE_90;
                }
                break;
            case 2:
                position.x = data->testX;
                position.z = data->testZ;
                MoveShortPositionAtHeading(&position.x, data->startHeading, 0, 0, -4000);
                MoveShortPositionAtHeading(&position.x, data->sweepAngle + (data->startHeading - ANGLE_270), 0, 0,
                                           -4000);
                data->sweepAngle -= 64;
                if (--data->extra.timer == 0) {
                    data->extra.timer = 64;
                    data->sequenceStep--;
                    data->startHeading += ANGLE_180;
                    data->sweepAngle = ANGLE_270;
                }
                break;
        }
    } else {
        switch (data->sequenceStep) {
            case 0:
                position.x = self->position.components.x.parts.units;
                position.z = self->position.components.z.parts.units;
                MoveShortPositionAtHeading(&position.x, self->rotation.heading, 0, 0, -2000);
                data->testX = position.x;
                data->testZ = position.z;
                data->startHeading = self->rotation.heading;
                data->sweepAngle = ANGLE_180;
                self->animation = 0;
                data->sequenceStep++;
            case 1:
                position.x = data->testX;
                position.z = data->testZ;
                MoveShortPositionAtHeading(&position.x, data->sweepAngle + data->startHeading, 0, 0, -2000);
                data->sweepAngle += 128;
                break;
        }
    }
    self->position.components.x.parts.units = position.x;
    self->position.components.z.parts.units = position.z;
}
