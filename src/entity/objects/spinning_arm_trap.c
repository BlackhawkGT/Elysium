#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "small_actors.h"
#include "state_tables.h"
#include "entity_views.h"
#include "hit_record.h"
#include "player.h"
#include "random.h"
#include "spinning_arm_trap_functions.h"
#include "struct_copies.h"
#include "world_units.h"
#include "math_macros.h"
#include "cached_player_position.h"
#include "sound_names.h"
#include "entity_model_parts.h"

/* 0x800ED6A0 */
void SpinningArmTrap_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    short topSpeed;
    int turnAcceleration;
    SpinningArmTrapData *data = SPINNING_ARM_TRAP_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_spinningArmTrapCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    topSpeed = g_spinningArmTrapTopSpeeds[self->variant];
    data->topSpeed = topSpeed;
    turnAcceleration = -2;
    if (topSpeed > 0) {
        turnAcceleration = 2;
    }
    self->turnAcceleration = turnAcceleration;
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED3C0 */
void UpdateSpinningArmTrap(Actor *self)
{
    EntityPosition savedPosition;
    short capsuleStart[3];
    short capsuleEnd[3];
    SpinningArmTrapData *data;
    EntityStats *stats;
    PartPosition *partPosition;
    self->previousAnimation = self->animation;
    data = SPINNING_ARM_TRAP_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_spinningArmTrapStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        {
            uint16_t *work = *g_sharedWorkHalves;
            work[1] += data->headTurn;
        }
        UpdateAnimationRootTransform(self);
        if (self->flags & ENTITY_VISIBLE) {
            data->hit.flags = 0;
            stats = g_entityStats[self->type];
            partPosition = GetModelPartPosition(self, 0);
            capsuleStart[0] = partPosition->x;
            capsuleStart[2] = partPosition->z;
            capsuleStart[1] = partPosition->y + 64;
            partPosition = GetModelPartPosition(self, 1);
            capsuleEnd[0] = partPosition->x;
            capsuleEnd[2] = partPosition->z;
            capsuleEnd[1] = partPosition->y + 64;
            AddHitCapsule(capsuleStart, 12, capsuleEnd, 12, &data->hit,
                          (self->index << 24) | (HIT_NO_LOCK_ON | 0x403000), (HIT_NO_DANGER_WARNING | HIT_ARMOR | 1));
            partPosition = GetModelPartPosition(self, 1);
            capsuleStart[0] = capsuleEnd[0] = partPosition->x;
            capsuleStart[2] = capsuleEnd[2] = partPosition->z;
            capsuleStart[1] = partPosition->y + 256;
            capsuleEnd[1] = partPosition->y + 700;
            AddHitCapsule(capsuleStart, 32, capsuleEnd, 32, &data->hit,
                          (self->index << 24) | (HIT_NO_LOCK_ON | 0x401000),
                          stats->contactDamage | (HIT_KNOCKDOWN | HIT_ARMOR | HIT_NO_DANGER_WARNING));
            data->hit.x = capsuleEnd[0];
            data->hit.z = capsuleEnd[2];
            savedPosition = self->position.coordinates;
            self->position.components.x.parts.units = capsuleEnd[0];
            self->position.components.y.parts.units = capsuleEnd[1];
            self->position.components.z.parts.units = capsuleEnd[2];
            AddShadow((struct EntityBody *)self, 96, 256, 0);
            self->position.coordinates = savedPosition;
        }
    }
}

/* 0x800ED7A0 */
void SpinningArmTrap_Spin(Actor *self)
{
    SpinningArmTrapData *data;
    int acceleration;
    uint32_t angleToPlayer;
    data = SPINNING_ARM_TRAP_DATA(self);
    switch (self->step) {
        case 0:
            acceleration = ACTOR_DATA(self)->turning.turnAcceleration;
            if ((self->turnSpeed > 0 ? self->turnSpeed : -self->turnSpeed) <=
                (data->topSpeed > 0 ? data->topSpeed : -data->topSpeed)) {
                self->turnSpeed += acceleration;
            } else {
                self->turnSpeed = data->topSpeed;
            }
            if ((data->hit.flags & HIT_TOUCH) != 0) {
                self->step = 1;
            }
            angleToPlayer = ShortestAngleDelta12(self->rotation.heading + ANGLE_90,
                                                 GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates));
            if (data->timer == 0 && angleToPlayer + 256 < ANGLE_45) {
                PlaySoundAt(SOUND_SPINNING_ARM_TRAP_SWING, &self->position.coordinates);
                data->timer = 15;
            }
            if (data->timer != 0) {
                data->timer--;
            }
            break;
        case 1:
            acceleration = ACTOR_DATA(self)->turning.turnAcceleration;
            if ((self->turnSpeed > 0 ? self->turnSpeed : -self->turnSpeed) >=
                (acceleration > 0 ? acceleration : -acceleration)) {
                self->turnSpeed -= acceleration;
            } else {
                self->turnSpeed = 0;
                data->waitTimer = 90;
                self->step = 2;
            }
            break;
        case 2:
            if (--data->waitTimer == 0) {
                self->step = 0;
            }
            break;
    }
    self->rotation.heading += self->turnSpeed;
    SPINNING_ARM_TRAP_DATA(self)->headTurn += -128 - self->turnSpeed;
}
