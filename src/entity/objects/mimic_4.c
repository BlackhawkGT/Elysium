#include "entity.h"
#include "dropped_pickup_spawning.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "mimic.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "actor_animation_status.h"
#include "player.h"
#include "entity_stats.h"
#include "hit_record.h"
#include "flag_names.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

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
