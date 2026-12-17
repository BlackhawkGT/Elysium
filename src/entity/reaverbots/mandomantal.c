#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mandomantal.h"
#include "player_position_words.h"
#include "random.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "player.h"
#include "struct_copies.h"
#include "hit_record.h"
#include "reaverbot_functions.h"
#include "entity_views.h"
#include "actor_motion_views.h"
#include "actor_animation_status.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800ED318 */
void Mandomantal_Init(Actor *self)
{
    int attached;
    MandomantalData *data = MANDOMANTAL_DATA(self);
    attached = AttachEntityModelVariant(self, &self->statsRow);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    self->maxLife = (uint16_t)g_entityStats[self->type][self->statsRow].life;
    self->life = (uint16_t)g_entityStats[self->type][self->statsRow].stunDamage;
    self->collisionShape = &g_mandomantalCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->animationFrame = 0;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell((uint32_t)self->index, 0);
    ResetScale(self);
}

/* 0x800EE574 */
uint32_t Mandomantal_TakeHit(Actor *self)
{
    uint32_t hit;
    int damage;
    int died;
    hit = MANDOMANTAL_DATA(self)->hit.flags;
    if ((hit & HIT_DAMAGE) != 0) {
        damage = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            damage = hit & HIT_DAMAGE;
        }
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
        if ((hit & HIT_HEAVY) != 0) {
            return 1;
        }
    }
    return 0;
}

/* 0x800EE610 */
int Mandomantal_TakeChipDamage(Actor *self)
{
    int damage;
    uint32_t hit = MANDOMANTAL_DATA(self)->hit.flags;
    if ((hit & HIT_DAMAGE) != 0) {
        damage = 0;
        if ((hit & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            damage = 1;
        }
        if (AddEntityLife(self, -damage) != 0) {
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800ED430 */
void Mandomantal_RunStep(Actor *self)
{
    self->tint = ENTITY_TINT_NORMAL;
    g_mandomantalSteps[self->step](self);
    Mandomantal_MoveWithCollision(self);
}

/* 0x800ED008 */
void UpdateMandomantal(Actor *self)
{
    MandomantalData *data;
    EntityStats *stats;
    uint32_t touchDamage;
    int flags;
    uint32_t noLockOn;
    PaddedShortVector partPoint;
    ShortVector onPart;
    self->previousAnimation = self->animation;
    data = MANDOMANTAL_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_mandomantalStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
        }
        UpdateAnimationRootTransform(self);
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 256;
        TransformPointByModelPart(self, 7, &onPart, &partPoint);
        *(PaddedShortVector *)&self->acceleration = partPoint;
        onPart.x = 0;
        onPart.y = 160;
        onPart.z = 192;
        TransformPointByModelPart(self, 0, &onPart, &partPoint);
        self->pitchSpeed = partPoint.x;
        self->turnSpeed = partPoint.y;
        self->pitchAcceleration = partPoint.z;
        if ((signed char)data->phaseTimer != 0)
            data->phaseTimer--;
        if (data->phase != 0)
            Mandomantal_SpawnElectricBall(self);
        stats = &g_entityStats[self->type][self->statsRow];
        data->hit.flags = 0;
        flags = data->status;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        onPart.x = 0;
        onPart.y = 64;
        onPart.z = -64;
        touchDamage = stats->contactDamage;
        TransformPointByModelPart(self, 0, &onPart, &partPoint);
        noLockOn = ((flags & MANDOMANTAL_NO_LOCK_ON) != 0) << 19;
        AddHitSphere(&partPoint.x, &data->hit, ((uint32_t)self->index << 24) | HIT_CLASS_ENEMY | noLockOn | 0x14,
                     touchDamage | HIT_BODY);
        if ((flags & MANDOMANTAL_ATTACKING) != 0) {
            onPart.x = 0;
            onPart.y = 0;
            onPart.z = -128;
            TransformPointByModelPart(self, 0, &onPart, &partPoint);
            AddHitSphere(&partPoint.x, &data->hit,
                         ((uint32_t)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | noLockOn | 0x28,
                         touchDamage | (HIT_KNOCKDOWN | HIT_BODY));
        }
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = -32;
        AddShadow((EntityBody *)self, 150, 672, 0);
        QueueCollisionProbe(self, 1, 0, 0);
    }
}

/* 0x800EE220 */
void Mandomantal_Defeated(Actor *self)
{
    Unit *debris;
    int remaining;
    int angle;
    int radius;
    int16_t *velocityAngle;
    MandomantalData *data = MANDOMANTAL_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->tint = ENTITY_TINT_NORMAL;
    switch (self->phase) {
        case 0:
            data->status = -0x7e;
            self->phase = 1;
            self->animation = 4;
            data->animationFrame = 0;
            velocityAngle = &rcossin_tbl[3072];
            *(uint32_t *)&self->velocity = 0;
            self->velocity.y = velocityAngle[0] * 0x80 >> 12;
            self->velocity.z = velocityAngle[1] * 0x80 >> 12;
        case 1:
            switch (self->subPhase) {
                case 0:
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        self->animation = 5;
                        self->subPhase = 1;
                    }
                    break;
                case 1:
                    if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                        self->animation = 6;
                        self->subPhase = 2;
                    }
                    break;
                case 2:
                    if (data->contact & MANDOMANTAL_HIT_FLOOR_OR_CEILING) {
                        ENTITY_START_PHASE(self, 2);
                    }
                    break;
            }
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, self->velocity.y,
                                  self->velocity.z);
            if (self->rotation.roll < -16) {
                self->rotation.roll += 16;
            } else if (self->rotation.roll > 16) {
                self->rotation.roll -= 16;
            } else {
                self->rotation.roll = 0;
            }
            Mandomantal_MoveWithCollision(self);
            break;
        case 2:
            switch (self->subPhase) {
                case 0:
                    data->timer = 8;
                    self->animation = 7;
                    self->subPhase = 1;
                    break;
                case 1:
                    remaining = 5;
                    do {
                        remaining--;
                        NEXT_RANDOM2();
                        angle = (g_randomSeed & ANGLE_MASK) - 1365;
                        NEXT_RANDOM2();
                        radius = (g_randomSeed & 0x3f) + 128;
                        debris = CreateCommonUnit();
                        if (debris != 0) {
                            debris->flags = 1;
                            debris->type = 3;
                            debris->variant = 0x1d;
                            debris->spawnFlags |= 6;
                            debris->position.x = (radius * (&rcossin_tbl[1])[(angle & ANGLE_MASK) * 2] >> 12) +
                                                 self->position.components.x.parts.units;
                            debris->position.y = self->position.components.y.parts.units;
                            debris->position.z = (radius * rcossin_tbl[(angle & ANGLE_MASK) * 2] >> 12) +
                                                 self->position.components.z.parts.units;
                            debris->spawn.values.spawnValue = (NEXT_RANDOM2() & 0xfff) + 0x40;
                        }
                    } while (remaining != 0);
                    if (--data->timer == 0) {
                        self->subPhase = 2;
                    }
                    break;
                case 2:
                    break;
            }
            break;
    }
}
