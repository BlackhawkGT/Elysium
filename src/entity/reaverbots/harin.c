#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "harin_states.h"
#include "hit_record.h"
#include "long_vector_views.h"
#include "main_resource_release.h"
#include "main_tables.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "puurian_harin_miroc.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800F0E84 */
void Harin_KnockedOffCeiling(Actor *self)
{
    uint16_t floorHeight;
    HarinData *data = (HarinData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 6;
            ENTITY_START_PHASE(self, 1);
            self->animation = 15;
            self->velocity.y = 0;
            self->acceleration.y = 64;
            self->collisionShape = &g_harinCeilingCollisionShape;
            return;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation = 16;
                return;
            }
            break;
        case 2:
            if ((data->contact & HARIN_HIT_FLOOR) != 0) {
                ENTITY_START_PHASE(self, 3);
                self->rotation.roll = 0;
                self->animation = 25;
                self->collisionShape = &g_harinCollisionShape;
                floorHeight = GetEntityFloorHeight(self);
                self->position.components.y.parts.units = floorHeight;
                self->spawn.settings.spawnSetting2 = 0;
                self->velocity.y = -768;
                PlaySoundAt(SOUND_HARIN_HIT_FLOOR, &self->position.coordinates);
            } else {
                self->velocity.y += self->acceleration.y;
                self->position.components.y.value = self->position.components.y.value + self->velocity.y * 4096;
            }
            return;
        case 3:
            if ((data->contact & HARIN_HIT_FLOOR) != 0 && self->velocity.y >= 0) {
                ENTITY_START_PHASE(self, 4);
                data->extra.timer = 40;
                PlaySoundAt(SOUND_HARIN_HIT_FLOOR, &self->position.coordinates);
            } else {
                self->velocity.y += self->acceleration.y;
                self->position.components.y.value = self->position.components.y.value + self->velocity.y * 4096;
            }
            return;
        case 4:
            if (self->life >= 0) {
                data->extra.timer--;
                if (data->extra.timer == 0) {
                    ENTITY_START_PHASE(self, 5);
                    self->animation = 26;
                }
                return;
            }
            ENTITY_START_STATE(self, 2);
            return;
        case 5:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 6);
                self->animation = 20;
                self->velocity.y = -768;
                self->acceleration.y = 128;
                return;
            }
            break;
        case 6:
            if ((data->contact & HARIN_HIT_FLOOR) != 0) {
                ENTITY_START_PHASE(self, 7);
                PlaySoundAt(SOUND_HARIN_LAND, &self->position.coordinates);
                return;
            }
            if ((signed char)self->animationPose == 17) {
                self->previousAnimation = ANIMATION_NONE;
                data->animationFrame = 7;
            }
            if ((signed char)self->animationPose >= 13) {
                self->velocity.y += self->acceleration.y;
                MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, -320);
                return;
            }
            break;
        case 7:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                data->cooldown = 300;
            }
    }
}

/* 0x800F1110 */
void Harin_KnockedDown(Actor *self)
{
    HarinData *data = (HarinData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 6;
            ENTITY_START_PHASE(self, 1);
            self->animation = 18;
            self->collisionShape = &g_harinCollisionShape;
            self->velocity.y = -768;
            self->acceleration.y = 128;
            return;
        case 1:
            if ((data->contact & HARIN_HIT_FLOOR) != 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation = 24;
                PlaySoundAt(SOUND_HARIN_HIT_FLOOR, &self->position.coordinates);
                return;
            }
            self->velocity.y += self->acceleration.y;
            if ((signed char)self->animationPose == 6) {
                self->previousAnimation = ANIMATION_NONE;
                data->animationFrame = 6;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 320);
            return;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (self->life >= 0) {
                    ENTITY_START_PHASE(self, 3);
                    self->animation = 25;
                    data->extra.timer = 60;
                } else {
                    ENTITY_START_STATE(self, 2);
                }
                return;
            }
            break;
        case 3:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 4);
                self->animation = 26;
                return;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 5);
                self->animation = 20;
                self->velocity.y = -768;
                self->acceleration.y = 128;
                return;
            }
            break;
        case 5:
            if ((data->contact & HARIN_HIT_FLOOR) != 0) {
                ENTITY_START_PHASE(self, 6);
                PlaySoundAt(SOUND_HARIN_LAND, &self->position.coordinates);
                return;
            }
            if ((signed char)self->animationPose == 17) {
                self->previousAnimation = ANIMATION_NONE;
                data->animationFrame = 7;
            }
            if ((signed char)self->animationPose >= 13) {
                self->velocity.y += self->acceleration.y;
                MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, -320);
                return;
            }
            break;
        case 6:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F1344 */
void Harin_FireShot(Actor *self)
{
    HarinData *data = HARIN_DATA(self);
    uint16_t heading;
    SceneObject *projectile;
    PartPosition *partPosition;
    switch (self->phase) {
        case 0:
            data->status = 0x24;
            ENTITY_START_PHASE(self, 1);
            self->animation = 6;
            return;
        case 1:
            if ((signed char)self->animationPose == 5) {
                PlaySoundAt(SOUND_HARIN_ATTACK, &self->position.coordinates);
            }
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation = 7;
                data->extra.timer = 30;
                projectile = CreateStageObject();
                if (projectile != 0) {
                    partPosition = GetModelPartPosition(self, 0);
                    projectile->flags = 1;
                    projectile->type = 0x31;
                    projectile->variant = 0;
                    projectile->statsRow = 0;
                    projectile->spawnFlags |= 2;
                    projectile->position.components.x.parts.units = partPosition->x;
                    projectile->position.components.y.parts.units = partPosition->y;
                    projectile->position.components.z.parts.units = partPosition->z;
                    projectile->rotation.pitch = 0;
                    heading = self->rotation.heading;
                    projectile->rotation.heading = heading;
                    projectile->rotation.roll = 0;
                    return;
                }
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 8;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F14BC */
void Harin_FireThreeShots(Actor *self)
{
    HarinData *data = HARIN_DATA(self);
    SceneObject *projectile;
    PartPosition *partPosition;
    int i;
    switch (self->phase) {
        case 0:
            data->status = 0x24;
            ENTITY_START_PHASE(self, 1);
            self->animation = 9;
            return;
        case 1:
            if ((signed char)self->animationPose == 5) {
                PlaySoundAt(SOUND_HARIN_ATTACK, &self->position.coordinates);
            }
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation = 10;
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 11;
                for (i = 0; i < 3; i++) {
                    projectile = CreateStageObject();
                    if (projectile != 0) {
                        partPosition = GetModelPartPosition(self, 0);
                        projectile->flags = 1;
                        projectile->type = 0x31;
                        projectile->variant = 1;
                        projectile->statsRow = 0;
                        projectile->spawnFlags |= 2;
                        projectile->position.components.x.parts.units = partPosition->x;
                        projectile->position.components.y.parts.units = partPosition->y;
                        projectile->position.components.z.parts.units = partPosition->z;
                    }
                }
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F0CF0 */
void Harin_JumpToCeiling(Actor *self)
{
    HarinData *data = HARIN_DATA(self);
    switch (self->phase) {
        case 0:
            if ((signed char)self->spawn.settings.spawnSetting == 0) {
                data->status = 6;
                ENTITY_START_PHASE(self, 1);
                self->animation = 17;
                self->velocity.y = 0;
                self->acceleration.y = 0;
                data->extra.timer = 4;
            } else {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
                self->velocity.y = -1792;
                self->acceleration.y = 64;
                self->rotation.roll = 0;
            }
            break;
        case 2:
            self->rotation.roll += 128;
            if (self->rotation.roll == ANGLE_180) {
                ENTITY_START_PHASE(self, 3);
            }
        case 3:
            if ((data->contact & HARIN_HIT_CEILING) != 0) {
                self->position.components.y.parts.units -= 128;
                ENTITY_START_STATE(self, 0x401);
                self->collisionShape = &g_harinCeilingCollisionShape;
                return;
            }
            if (self->position.components.y.parts.units <= -1024) {
                self->position.components.y.parts.units = -1024;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                self->rotation.roll = ANGLE_180;
                self->spawn.settings.spawnSetting2 = 1;
                PlaySoundAt(SOUND_HARIN_CLING_TO_CEILING, &self->position.coordinates);
            }
    }
    self->velocity.y += self->acceleration.y;
    self->position.components.y.value = (uint32_t)self->position.components.y.value + self->velocity.y * 4096;
}

/* 0x800F0730 */
void Harin_WaitAndChooseMove(Actor *self)
{
    int random;
    HarinData *data = HARIN_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                self->animation = 0;
            }
            random = rand();
            data->extra.timer = ((uint16_t)random & 0xc) + 24;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                    self->collisionShape = &g_harinCollisionShape;
                    if ((data->cooldown == 0) && ((signed char)self->spawn.settings.spawnSetting == 0)) {
                        self->step = 3;
                        ENTITY_RESET_PHASE(self);
                        return;
                    }
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                self->collisionShape = &g_harinCeilingCollisionShape;
                data->cooldown = 90;
            }
    }
}

/* 0x800F1644 */
void Harin_FireShotStream(Actor *self)
{
    HarinData *data = HARIN_DATA(self);
    short fireTimer;
    SceneObject *projectile;
    PartPosition *partPosition;
    switch (self->phase) {
        case 0:
            data->status = 0x24;
            ENTITY_START_PHASE(self, 1);
            self->animation = 12;
            return;
        case 1:
            if ((signed char)self->animationPose == 5) {
                PlaySoundAt(SOUND_HARIN_ATTACK, &self->position.coordinates);
            }
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 2);
                self->animation = 13;
                data->extra.timer = 0;
                return;
            }
            break;
        case 2:
            fireTimer = --data->extra.timer;
            if (fireTimer == -1) {
                data->extra.timer = 5;
                projectile = CreateStageObject();
                if (projectile != 0) {
                    partPosition = GetModelPartPosition(self, 0);
                    projectile->flags = 1;
                    projectile->type = 0x31;
                    projectile->variant = 2;
                    projectile->statsRow = 0;
                    projectile->spawnFlags |= 2;
                    projectile->position.components.x.parts.units = partPosition->x;
                    projectile->position.components.y.parts.units = partPosition->y;
                    projectile->position.components.z.parts.units = partPosition->z;
                }
            }
            if ((signed char)self->animationStatus < 0) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 14;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F0674 */
void Harin_RunStep(Actor *self)
{
    HarinData *data = HARIN_DATA(self);
    if (data->cooldown != 0) {
        data->cooldown--;
    }
    self->tint = ENTITY_TINT_NORMAL;
    g_harinSteps[self->step](self);
    Harin_MoveWithCollision(self);
    if (((data->status & HARIN_IGNORES_WALLS) == 0) && ((data->contact & (HARIN_HIT_WALL_X | HARIN_HIT_WALL_Z)) != 0)) {
        ENTITY_START_STATE(self, 0x901);
    }
    if ((data->status & HARIN_IGNORES_HITS) == 0) {
        Harin_TakeHit(self);
    }
}

/* 0x800F1AF0 */
uint32_t Harin_MoveWithCollision(Actor *self)
{
    HarinData *data = HARIN_DATA(self);
    int result;
    uint32_t collision;
    data->contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        self->mapCollision = collision;
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL_X) != 0) {
            data->contact |= HARIN_HIT_WALL_X;
        }
        if ((collision & COLLISION_WALL_Z) != 0) {
            data->contact |= HARIN_HIT_WALL_Z;
        }
        if ((collision & COLLISION_CEILING) != 0) {
            data->contact |= HARIN_HIT_CEILING;
        }
        if ((collision & COLLISION_FLOOR) != 0) {
            data->contact |= HARIN_HIT_FLOOR;
        }
        if ((data->status & HARIN_BOUNCES) != 0) {
            result = ReflectAnglesOnCollision(&self->rotation, collision);
            if (result != 0) {
                data->contact |= HARIN_REFLECTED;
            }
        }
        data->wallSides = (uint16_t)collision & 7;
    }
    return 0;
}

/* 0x800F0830 */
void Harin_CrawlOnCeiling(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    HarinData *data = HARIN_DATA(self);
    int random;
    uint32_t angleToPlayer;
    int distance;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 0;
            data->extra.timer = 15;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                random = rand();
                data->aimOffsetX = ((uint16_t)random & 0x3ff) - 512;
                random = rand();
                data->aimOffsetZ = ((uint16_t)random & 0x3ff) - 512;
                random = rand();
                data->unusedAimOffset = ((uint16_t)random & 0x1ff) - 256;
                angleToPlayer = Harin_TurnTowardPlayer(self, 640, 0);
                if (angleToPlayer < 1280) {
                    ENTITY_START_PHASE(self, 3);
                    self->animation = 2;
                } else {
                    ENTITY_START_PHASE(self, 2);
                    self->animation = 4;
                }
            }
            break;
        case 2:
            if (data->cooldown == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                break;
            }
            angleToPlayer = Harin_TurnTowardPlayer(self, 640, 48);
            if (angleToPlayer < 1280) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 2;
                break;
            }
            if ((int)(signed char)self->animationPose % 6 == 0)
                PlaySoundAt(SOUND_HARIN_STEP, &self->position.coordinates);
            break;
        case 3:
            if (data->cooldown == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
                break;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -800);
            angleToPlayer = Harin_TurnTowardPlayer(self, 1024, 48);
            if (ANGLE_180 < angleToPlayer) {
                ENTITY_RESET_PHASE(self);
                break;
            }
            if ((signed char)self->animationPose == 3 || (signed char)self->animationPose == 7)
                PlaySoundAt(SOUND_HARIN_STEP, &self->position.coordinates);
            break;
        default:
            break;
    }
    distance = GetDistanceXZ(&self->position.coordinates, &g_playerEntity.position.coordinates);
    if (distance < 768) {
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0B14 */
void Harin_WalkTowardPlayer(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int random;
    HarinData *data = (HarinData *)&self->data;
    uint32_t angleToPlayer;
    int distance;
    signed char poseRemainder;
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->animation = 1;
            data->extra.timer = 30;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                random = rand();
                data->aimOffsetX = ((uint16_t)random & 0x3ff) - 512;
                random = rand();
                data->aimOffsetZ = ((uint16_t)random & 0x3ff) - 512;
                angleToPlayer = Harin_TurnTowardPlayer(self, 640, 0);
                if (angleToPlayer < 1280) {
                    ENTITY_START_PHASE(self, 3);
                    self->animation = 3;
                } else {
                    ENTITY_START_PHASE(self, 2);
                    self->animation = 4;
                }
            }
            break;
        case 2:
            angleToPlayer = Harin_TurnTowardPlayer(self, 640, 24);
            if (angleToPlayer < 1280) {
                ENTITY_START_PHASE(self, 3);
                self->animation = 3;
                break;
            }
            poseRemainder = (signed char)self->animationPose % 6;
            if (poseRemainder == 0) {
                PlaySoundAt(SOUND_HARIN_STEP, &self->position.coordinates);
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -800);
            angleToPlayer = Harin_TurnTowardPlayer(self, 1024, 24);
            if (ANGLE_180 < angleToPlayer) {
                ENTITY_RESET_PHASE(self);
                break;
            }
            if ((self->animationPose & 7) == 0) {
                PlaySoundAt(SOUND_HARIN_STEP, &self->position.coordinates);
            }
            break;
        default:
            break;
    }
    distance = GetDistanceXZ(&self->position.coordinates, &g_playerEntity.position.coordinates);
    if (distance < 1280) {
        self->step = 8;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x80101328 */
CollisionShape g_harinCollisionShape = { -192, 192, -192, 0, -192, 192 };

/* 0x80101334 */
CollisionShape g_harinCeilingCollisionShape = { -192, 192, 0, 192, -192, 192 };

/* 0x800F03E4 */
void UpdateHarin(Actor *self)
{
    HarinData *data = HARIN_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    uint32_t status;
    EntityStats *stats;
    uint32_t noLockOn;
    short *previousX;
    short *previousZ;
    void *partPosition;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_harinStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
            data->animationFrame = 0;
        }
        previousX = &self->previousPosition.x.parts.units;
        previousZ = &self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        status = data->status;
        data->hit.flags = 0;
        data->hit.x = *previousX;
        data->hit.z = *previousZ;
        if ((status & HARIN_NO_HIT_SPHERE) == 0) {
            noLockOn = (status >> 7) << 19;
            partPosition = GetModelPartPosition(self, 0);
            AddHitSphere(partPosition, &data->hit,
                         ((uint32_t)self->index << 24) | ((noLockOn | (0x2800u << 9)) & 0x00ffffffu) |
                             ((uint32_t)stats->hitStrength << 9) | (uint32_t)(stats->stunDamage >> 2),
                         stats->contactDamage | HIT_BODY);
        }
        AddShadow((struct EntityBody *)self, 60, 256, 0);
    }
}

/* 0x800F1A50 */
uint32_t Harin_TakeHit(Actor *self)
{
    int lifeLost;
    uint32_t damage;
    HarinData *data = HARIN_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        lifeLost = damage;
        AddEntityLife(self, -lifeLost);
        data->damageUntilRetreat -= lifeLost;
        if ((data->damageUntilRetreat <= 0) || (self->life < 0)) {
            data->damageUntilRetreat = 800;
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                ENTITY_START_STATE(self, 0x501);
            } else {
                ENTITY_START_STATE(self, 0x401);
            }
        }
    }
    return 0;
}

/* 0x800F17CC */
void Harin_TurnAwayFromWall(Actor *self)
{
    int turn;
    HarinData *data = (HarinData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 4;
            ENTITY_START_PHASE(self, 1);
            self->animation = 4;
            if (self->spawn.settings.spawnSetting2 == 0) {
                self->animation = 4;
            }
            data->targetHeading = ((uint16_t)rand() & 0x3ff) + g_harinHeadings[data->wallSides] - ANGLE_45;
            break;
        case 1:
            turn = 48;
            if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
                turn = 24;
            }
            turn = TurnEntityToward((struct EntityBody *)self, data->targetHeading, turn);
            if (turn + 512U < 1024) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F0A60 */
int Harin_TurnTowardPlayer(Actor *self, int bias, int turnSpeed)
{
    int heading;
    EntityPosition target;
    HarinData *data = HARIN_DATA(self);
    target = g_player.position.coordinates;
    target.x.parts.units += data->aimOffsetX;
    target.z.parts.units += data->aimOffsetZ;
    heading = GetHeadingTo(&target, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, heading, turnSpeed);
    return ShortestAngleDelta12(self->rotation.heading, heading) + bias;
}
