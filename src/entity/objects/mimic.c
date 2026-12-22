#include "actor_animation_status.h"
#include "angles.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "dropped_pickup_spawning.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "mimic.h"
#include "mimic_shooting.h"
#include "object_functions.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"

/* 0x80100E58 */
CollisionShape g_mimicCollisionShape = { -192, 192, -128, 0, -192, 192 };

/* 0x80100E64 */
CollisionCylinder g_mimicExtraCollisionShapes[1] = { { 0, 0, 0, 32, -64, 64 } };

/* 0x800EF458 */
void Mimic_InitWithAreaSignal(Actor *self)
{
    uint8_t areaSignal;
    uint32_t result;
    int life;
    int variant;
    MimicData *data = MIMIC_DATA(self);
    result = AttachEntityModelVariant(self, g_mimicModel);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 11;
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type][self->statsRow].life;
    self->maxLife = life;
    self->life = life;
    self->collisionShape = &g_mimicCollisionShape;
    self->extraCollisionShapes = g_mimicExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hitsLeft = 4;
    data->walkTimer = 0;
    data->walkMode = 1;
    data->playsAnimation = 1;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    variant = self->variant;
    data->hit.flags = 0;
    if (variant != 0) {
        if (variant >= 3) {
            if (variant <= 4) {
                areaSignal = FindAreaSignalForEntity(self, variant);
                data->areaSignal = areaSignal;
            }
        }
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800F0960 */
void FireMimicShotAtPlayer(Actor *self, int height)
{
    SceneObject *shot;
    EntityStats *stats;
    int heading;
    int delta;
    shot = CreateStageObject();
    stats = g_entityStats[self->type] + self->statsRow;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    delta = ShortestAngleDelta12(self->rotation.heading, heading);
    if (delta < -1024) {
        heading += -ANGLE_90 - delta;
    } else if (delta > 1024) {
        heading += ANGLE_90 - delta;
    }
    if (shot != 0) {
        shot->flags = 1;
        shot->type = 7;
        shot->variant = 1;
        shot->spawnFlags |= 2;
        shot->position.components.x.value = self->position.components.x.value;
        shot->position.components.y.value = self->position.components.y.value - height;
        shot->position.components.z.value = self->position.components.z.value;
        shot->rotation.pitch = 0;
        shot->rotation.heading = heading;
        shot->rotation.roll = 0;
        shot->velocity.x = 0;
        shot->velocity.y = -384;
        heading = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) << 4;
        heading = heading / 16;
        shot->velocity.z = -heading;
        shot->acceleration.y = 48;
        shot->moveHeading = 32;
        shot->spawn.values.spawnValue = stats->shotDamage;
        shot->spawn.values.spawnValue2 = 0xad;
        PlaySoundAt(SOUND_MIMIC_FIRE, &self->position.coordinates);
    }
}

/* 0x800EFD78 */
void Mimic_ShootAtPlayer(Actor *self)
{
    EntityPosition spot = {0}; /* original stack */
    MimicData *data = MIMIC_DATA(self);
    switch (self->phase) {
        case 0:
            self->previousAnimation = ANIMATION_NONE;
            self->phase++;
            self->animation = 9;
            PlaySoundAt(0x127, &self->position.coordinates);
            data->status = 0x8c;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 11;
                self->phase++;
                data->playsAnimation = 1;
                data->status |= MIMIC_NO_HIT_SPHERES;
                QueueCollisionProbe(self, 1, 0, 0);
                return;
            }
            break;
        case 2:
            spot.x.parts.units = data->aimX;
            spot.z.parts.units = data->aimZ;
            if (GetDistanceXZ(&spot, &g_player.position.coordinates) < 250) {
                self->animation = 11;
                self->phase++;
                data->playsAnimation = 0;
                data->status = 0;
            } else {
                QueueCollisionProbe(self, 1, 0, 0);
            }
            return;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                data->extra.timer = 25;
                FireMimicShotAtPlayer(self, 0x320000);
                return;
            }
            break;
        case 5:
            if (--data->extra.timer == 0) {
                spot.x.parts.units = data->aimX;
                spot.z.parts.units = data->aimZ;
                if (GetDistanceXZ(&spot, &g_player.position.coordinates) < 250) {
                    self->phase--;
                } else {
                    self->phase++;
                    self->animation = 12;
                }
                return;
            }
            break;
        case 3:
        case 6:
            self->phase++;
            return;
        case 7:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EFF8C */
void Mimic_ShootBurst(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->animation = 11;
            self->phase++;
            data->playsAnimation = 0;
#if MML2_REGION_US
            PlaySoundAt(SOUND_TREASURE_CHEST_OPEN, &self->position.coordinates);
#endif
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                data->extra.timer = 25;
                data->moveHeading = 6;
                return;
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                if (--data->moveHeading == -1) {
                    self->animation = 12;
                    self->phase++;
#if MML2_REGION_US
                    PlaySoundAt(SOUND_TREASURE_CHEST_CLOSE, &self->position.coordinates);
#endif
                } else {
                    data->extra.timer = 15;
                    FireMimicShotAtPlayer(self, 0x320000);
                }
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

/* 0x800F0544 */
void Mimic_DieAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Model *explosion;
    MimicData *data = MIMIC_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        *(volatile uint16_t *)&data->extra.timer = 20;
        if (self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 0;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 48;
            explosion->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        EntityStats *stats = g_entityStats[self->type];
        stats += self->statsRow;
        DropPickups(&self->position.coordinates, stats->dropTable);
        RemoveActor(self);
        return;
    }
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    Mimic_MoveWithCollision(self);
    if ((signed char)self->wasAirborne != 0 && self->airborne == 0) {
        self->velocity.z = 0;
        self->velocity.x = 0;
    }
}

/* 0x800EBB54 */
void Mimic_Unused(void)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
}

/* 0x800EBDA4 */
void Mimic_ClearCollisionLinks(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    ClearCollisionLinksForOwner(self);
    RemoveActor(self);
}

/* 0x800ED8E8 */
void Mimic_FollowSceneCommands(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityPosition *position;
    int turn;
    signed char walkTimer;
    int heading;
    MimicData *data = MIMIC_DATA(self);
    if (data->startWalk != 0) {
        data->startWalk = 0;
        data->status = 0;
        switch (data->walkMode) {
            case 1:
            case 2:
                goto turnTowardPlayer;
            case 3:
                self->phase = 4;
                self->animation = 1;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            case 4:
                self->phase = 5;
                self->animation = 9;
                PlaySoundAt(0x127, &self->position.coordinates);
        }
    }
    switch (self->phase) {
        case 0:
            self->phase++;
            self->animation = 2;
            data->walkMode = 1;
            data->playsAnimation = 0;
            PlaySoundAt(0x126, &self->position.coordinates);
            data->status = 0;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            turnTowardPlayer:
                self->phase = 2;
                self->animation = 8;
                heading = GetHeadingTo(&self->position.coordinates, &g_cachedPlayerPosition);
                turn = heading - self->rotation.heading;
                turn &= ANGLE_MASK;
                if (turn >= 2048) {
                    self->phase++;
                    turn = 0xfff - turn;
                }
                turn /= 128;
                data->moveHeading = turn;
                data->walkTimer = 32;
                data->walkMode = 2;
                break;
            }
            break;
        case 2:
            turn = self->rotation.heading;
            turn += 128;
            turn &= ANGLE_MASK;
            self->rotation.heading = turn;
            data->moveHeading--;
            if (data->moveHeading == 0) {
                self->phase = 4;
                self->animation = 1;
                data->walkMode = 3;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            }
            break;
        case 3:
            turn = self->rotation.heading;
            turn -= 128;
            turn &= ANGLE_MASK;
            self->rotation.heading = turn;
            data->moveHeading--;
            if (data->moveHeading == 0) {
                self->phase = 4;
                self->animation = 1;
                data->walkMode = 3;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            }
            break;
        case 4:
            position = &self->position.coordinates;
            heading = GetHeadingTo(position, &g_cachedPlayerPosition);
            TurnEntityToward((struct EntityBody *)self, heading, 51);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -512);
            if ((signed char)self->animationPose == 2 || (signed char)self->animationPose == 12) {
                PlaySoundAt(SOUND_MIMIC_STEP, position);
            }
            walkTimer = --data->walkTimer;
            if (walkTimer == 0) {
                self->phase = 5;
                self->animation = 9;
                data->walkMode = 4;
                PlaySoundAt(0x127, &self->position.coordinates);
                break;
            }
            break;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    Mimic_MoveWithCollision(self);
}

/* 0x800F00B8 */
void Mimic_WalkByMotionCues(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    if (data->startWalk != 0) {
        data->startWalk = 0;
        data->status = 0;
        switch (data->walkMode) {
            case 1:
                goto start;
            case 5:
                self->phase = 2;
                self->animation = 1;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            case 6:
                self->phase = 3;
                self->animation = 8;
                break;
            case 7:
                self->phase = 4;
                self->animation = 8;
                break;
        }
    }
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            data->walkMode = 1;
            data->playsAnimation = 0;
            PlaySoundAt(0x126, &self->position.coordinates);
            data->status = 0x10;
        case 1:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
            start:
                self->phase = 2;
                self->animation = 1;
                data->walkTimer = 64;
                data->walkMode = 5;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                return;
            }
            break;
        case 2:
            if (--data->walkTimer == 0) {
                self->phase = 3;
                self->animation = 8;
                data->moveHeading = self->rotation.heading + ANGLE_180;
                data->walkMode = 6;
                data->walkTimer = 64;
            }
            if (ACTOR_ANIMATION_POSE(self) == 2 || ACTOR_ANIMATION_POSE(self) == 12) {
                PlaySoundAt(SOUND_MIMIC_STEP, &self->position.coordinates);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -512);
            return;
        case 3:
            if (self->subPhase == 0) {
                if (TurnEntityToward((struct EntityBody *)self, data->moveHeading, 51) == 0) {
                    self->animation = 1;
                    self->subPhase++;
                    return;
                }
                break;
            }
            if (--data->walkTimer == 0) {
                ENTITY_START_PHASE(self, 4);
                self->animation = 8;
                data->moveHeading = self->rotation.heading + ANGLE_180;
                data->walkMode = 7;
            }
            if (ACTOR_ANIMATION_POSE(self) == 2 || ACTOR_ANIMATION_POSE(self) == 12) {
                PlaySoundAt(SOUND_MIMIC_STEP, &self->position.coordinates);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -512);
            return;
        case 4:
            if (self->subPhase == 0) {
                if (TurnEntityToward((struct EntityBody *)self, data->moveHeading, 51) == 0) {
                    self->animation = 9;
                    self->subPhase++;
                    PlaySoundAt(0x127, &self->position.coordinates);
                    return;
                }
            } else if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EF590 */
void Mimic_UpdateAndRunState(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    if ((MIMIC_DATA(self)->status & 2) == 0) {
        Mimic_TakeDamage(self);
    }
    g_mimicSteps[self->step](self);
}

void Mimic_AbandonedMine_UpdateAndRunState(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    if ((MIMIC_DATA(self)->status & 2) == 0) {
        Mimic_TakeDamage(self);
    }
    g_abandonedMineMimicSteps[self->step](self);
}

/* 0x800EFBE4 */
void Mimic_ThrowPickups(Actor *self)
{
    EntityPosition point;
    short throw[4];
    EntityPosition *position;
    MimicData *data = MIMIC_DATA(self);
    switch (self->phase) {
        case 0:
            self->phase++;
            self->animation = 4;
            return;
        case 1:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->phase++;
                position = &self->position.coordinates;
                point = *position;
                MovePositionAtHeading(&point, self->rotation.heading, 0, 0, -4800);
                data->aimX = point.x.parts.units;
                data->aimZ = point.z.parts.units;
                data->extra.timer = 15;
                throw[0] = 0;
                throw[1] = -512;
                throw[2] = -192;
                throw[3] = self->rotation.heading | 0x8000;
                point = *position;
                point.y.value -= 0xdc0000;
                ThrowPickups(&point, (uint32_t *) throw, 3);
                return;
            }
            break;
        case 2:
            if (--data->extra.timer == 0) {
                self->animation = 5;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F0820 */
uint32_t Mimic_MoveWithCollision(Actor *self)
{
    int result;
    uint32_t hit;
    MimicData *data = MIMIC_DATA(self);
    data->contact = 0;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        hit = MoveEntityWithMapCollision((struct EntityBody *)self);
        ReflectAnglesOnCollision(&self->rotation, hit);
        if ((int)hit < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((hit & 0x300) != 0) {
            data->contact |= 1;
        }
        if ((hit & 0xc00) != 0) {
            data->contact |= 2;
        }
    } else {
        hit = FindAreaZone(&self->position.coordinates);
        if (hit != 0) {
            hit = CollideEntityWithAreaZone((struct EntityBody *)self, hit);
            if ((hit & 0x300) != 0) {
                data->contact |= 1;
            }
            if ((hit & 0xc00) != 0) {
                data->contact |= 2;
            }
        }
    }
    QueueCollisionBody(self);
    result = GetEntityFloorHeight((EntityBody *)self);
    if (self->airborne == 0 && *(signed char *)&self->onEntity == 0) {
        if (result - self->position.components.y.parts.units > 16) {
            data->contact |= 8;
            return 1;
        }
        self->position.components.y.parts.units = result;
    }
    return 0;
}

#define MIMIC_ATTACK_HIT_SPHERE 0x20

/* 0x800EFA84 */
void Mimic_PlayAnimation2WithSound(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            data->playsAnimation = 0;
            PlaySoundAt(0x126, &self->position.coordinates);
            data->status = 0;
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                data->extra.timer = 1;
            }
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->phase++;
                self->animation = 3;
                data->extra.timer = 3;
                return;
            }
            break;
        case 3:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->phase++;
                data->status |= MIMIC_ATTACK_HIT_SPHERE;
            }
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->phase++;
                data->status &= ~MIMIC_ATTACK_HIT_SPHERE;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F04BC */
void Mimic_WaitThirtyFrames(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    if (self->phase == 0) {
        data->status = 0xe;
        self->phase++;
        data->extra.timer = 30;
        if (self->variant != 3) {
            self->animation = 7;
        } else {
            self->animation = 10;
        }
    }
    data->extra.timer--;
    if (data->extra.timer == 0) {
        self->phase = 0;
        self->step++;
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800F0374 */
void Mimic_PlayAnimationByVariant(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 2;
            self->phase++;
            if (self->variant == 3) {
                self->animation = 10;
            } else {
                self->animation = 6;
            }
            data->extra.timer = 15;
            data->playsAnimation = 0;
            return;
        case 1:
            if (--data->extra.timer == 0) {
                data->startWalk = 1;
                switch (self->variant) {
                    case 1:
                        self->step = 1;
                        ENTITY_RESET_PHASE(self);
                        return;
                    case 2:
                        self->step = 3;
                        ENTITY_RESET_PHASE(self);
                        return;
                    case 3:
                        self->animation = 12;
                        self->phase++;
                        return;
                    case 4:
                        self->step = 6;
                        ENTITY_RESET_PHASE(self);
                        return;
                    default:
                        return;
                }
            }
            break;
        case 2:
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EF148 */
void UpdateMimic(Actor *self)
{
    MimicData *data;
    EntityStats *stats;
    int hitState;
    uint32_t noLockOn;
    PartPosition *partPosition;
    PartPosition center;
    self->previousAnimation = self->animation;
    data = MIMIC_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_mimicStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->playsAnimation == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        stats = &g_entityStats[self->type][self->statsRow];
        hitState = data->status;
        partPosition = GetModelPartPosition(self, 0);
        noLockOn = ((hitState & MIMIC_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitState & MIMIC_NO_HIT_SPHERES) == 0) {
            if ((hitState & MIMIC_ATTACK_HIT_SPHERE) != 0) {
                center = *partPosition;
                MoveShortPositionAtHeading(&center.x, self->rotation.heading, 0, 0, -1280);
                AddHitSphere(&center.x, &data->hit,
                             (self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (((stats->hitStrength << 9) | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) |
                                 (stats->stunDamage >> 2),
                             stats->attackDamage | HIT_BODY);
            } else {
                center = *partPosition;
                center.y -= 40;
                AddHitSphere(&center.x, &data->hit,
                             (self->index << 24) |
                                 ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu) |
                                 (stats->hitStrength << 9) | (stats->hitRadiusData.hitRadius >> 2),
                             stats->shotDamage | HIT_BODY);
                if ((data->status & MIMIC_UPPER_HIT_SPHERE) != 0) {
                    center.y += 120;
                    AddHitSphere(&center.x, &data->hit,
                                 (self->index << 24) |
                                     ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu) |
                                     (stats->hitStrength << 9) | 0x14,
                                 stats->shotDamage | HIT_BODY);
                }
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((EntityBody *)self, 48, 352, 0);
        }
    }
}

void UpdateMimic_AbandonedMine(Actor *self)
{
    MimicData *data;
    EntityStats *stats;
    int hitState;
    uint32_t noLockOn;
    PartPosition *partPosition;
    PartPosition center;
    self->previousAnimation = self->animation;
    data = MIMIC_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_abandonedMineMimicStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (data->playsAnimation == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        stats = &g_entityStats[self->type][self->statsRow];
        hitState = data->status;
        partPosition = GetModelPartPosition(self, 0);
        noLockOn = ((hitState & MIMIC_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((hitState & MIMIC_NO_HIT_SPHERES) == 0) {
            if ((hitState & MIMIC_ATTACK_HIT_SPHERE) != 0) {
                center = *partPosition;
                MoveShortPositionAtHeading(&center.x, self->rotation.heading, 0, 0, -1280);
                AddHitSphere(&center.x, &data->hit,
                             (self->index << 24) | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                                 (((stats->hitStrength << 9) | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) |
                                 (stats->stunDamage >> 2),
                             stats->attackDamage | HIT_BODY);
            } else {
                center = *partPosition;
                center.y -= 40;
                AddHitSphere(&center.x, &data->hit,
                             (self->index << 24) |
                                 ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu) |
                                 (stats->hitStrength << 9) | (stats->hitRadiusData.hitRadius >> 2),
                             stats->shotDamage | HIT_BODY);
                if ((data->status & MIMIC_UPPER_HIT_SPHERE) != 0) {
                    center.y += 120;
                    AddHitSphere(&center.x, &data->hit,
                                 (self->index << 24) |
                                     ((noLockOn | (HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY)) & 0x00ffffffu) |
                                     (stats->hitStrength << 9) | 0x14,
                                 stats->shotDamage | HIT_BODY);
                }
            }
        }
        if (*(uint16_t *)&self->state != 2) {
            AddShadow((EntityBody *)self, 48, 352, 0);
        }
    }
}

/* 0x800EBEEC */
uint32_t Mimic_TakeDamage(Actor *self)
{
    uint32_t hit;
    int damage;
    int lifeLost;
    MimicData *data = MIMIC_DATA(self);
    hit = data->hit.flags;
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            if (--data->hitsLeft <= 0) {
                data->hitsLeft = 4;
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            lifeLost = damage;
        }
        if ((hit & 0x7000000) != 0) {
            data->moveHeading = data->hitHeading;
            if ((hit & 0x6000000) != 0) {
                self->step = 8;
                ENTITY_RESET_PHASE(self);
                self->tint = ENTITY_TINT_FLASH;
            }
            lifeLost = damage;
        }
        if (AddEntityLife(self, -lifeLost) != 0) {
            self->step = 9;
            ENTITY_RESET_PHASE(self);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800EF5F0 */
void Mimic_WaitForExamine(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    data->startWalk = 0;
    data->walkMode = 0;
    if (self->phase == 0) {
        self->phase++;
        self->animation = 11;
        data->playsAnimation = 1;
        *(signed char *)&self->parts[2].display |= PART_HIDDEN;
        *(signed char *)&self->parts[3].display |= PART_HIDDEN;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
        *(signed char *)&self->parts[5].display |= PART_HIDDEN;
        data->status = -0x71;
    }
    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&g_playerEntity.position.coordinates,
                                                                             &self->position.coordinates)) +
                   384) > 768) {
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapeCount = 1;
    }
    switch (self->variant) {
        case 3:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if (IsPlayerExaminingEntity(self) != 0) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        case 4:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if ((uint32_t)GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates) < 1024) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        default:
            if (IsPlayerExaminingEntity(self) == 0) {
                break;
            }
        hit:
            self->step = g_mimicWakeSteps[self->variant];
            ENTITY_RESET_PHASE(self);
            if (self->variant != 3) {
                self->parts[2].display &= ~PART_HIDDEN;
                self->parts[3].display &= ~PART_HIDDEN;
                self->parts[4].display &= ~PART_HIDDEN;
                self->parts[5].display &= ~PART_HIDDEN;
            }
            break;
    }
    QueueCollisionProbe(self, 1, 0, 0);
}

void Mimic_AbandonedMine_WaitForExamine(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    data->startWalk = 0;
    data->walkMode = 0;
    if (self->phase == 0) {
        self->phase++;
        self->animation = 11;
        data->playsAnimation = 1;
        *(signed char *)&self->parts[2].display |= PART_HIDDEN;
        *(signed char *)&self->parts[3].display |= PART_HIDDEN;
        *(signed char *)&self->parts[4].display |= PART_HIDDEN;
        *(signed char *)&self->parts[5].display |= PART_HIDDEN;
        data->status = -0x71;
    }
    if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&g_playerEntity.position.coordinates,
                                                                             &self->position.coordinates)) +
                   384) > 768) {
        self->extraCollisionShapeCount = 0;
    } else {
        self->extraCollisionShapeCount = 1;
    }
    switch (self->variant) {
        case 3:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if (IsPlayerExaminingEntity(self) != 0) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        case 4:
            if (ReadAreaSignal(data->areaSignal, 2) != 0) {
                goto hit;
            }
            if ((uint32_t)GetDistance3D(&self->position.coordinates, &g_playerEntity.position.coordinates) < 1024) {
                RaiseAreaSignal(data->areaSignal, 1);
            }
            break;
        default:
            if (IsPlayerExaminingEntity(self) == 0) {
                break;
            }
        hit:
            self->step = g_abandonedMineMimicWakeSteps[self->variant];
            ENTITY_RESET_PHASE(self);
            if (self->variant != 3) {
                self->parts[2].display &= ~PART_HIDDEN;
                self->parts[3].display &= ~PART_HIDDEN;
                self->parts[4].display &= ~PART_HIDDEN;
                self->parts[5].display &= ~PART_HIDDEN;
            }
            break;
    }
    QueueCollisionProbe(self, 1, 0, 0);
}
