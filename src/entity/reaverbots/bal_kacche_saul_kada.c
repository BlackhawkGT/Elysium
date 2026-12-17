#include "bal_kacche.h"
#include "bal_kacche_saul_kada_states.h"
#include "bal_kacche_defense_actions.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"
#include "entity_animation_functions.h"

/* 0x800F3118 */
void BalKacche_SaulKada_Init(Actor *self)
{
    uint16_t life;
    int attached;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    attached = AttachEntityModelVariant(self, &self->statsRow);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 6;
    self->flags |= ENTITY_VISIBLE;
    self->previousAnimation = ANIMATION_NONE;
    life = (g_entityStats[self->type] + self->variant * 2)[self->statsRow].life;
    self->collisionShape = &g_balKaccheSaulKadaCollisionShape;
    *(uint32_t *)&self->velocity = 0;
    self->extraCollisionShapes = g_balKaccheSaulKadaExtraCollisionShapes;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->acceleration.y = 64;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->hits[0].flags = 0;
    self->maxLife = life;
    self->life = life;
    data->status = 8;
    data->hits[1].flags = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
}

/* 0x800F33B8 */
void BalKacche_SaulKada_HangThenDrop(Actor *self)
{
    uint32_t collision;
    int distance;
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    switch (self->phase) {
        case 0:
            distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
            if (distance < 1792) {
                self->velocity.y = 0;
                self->acceleration.y = 64;
                self->phase++;
                self->airborne = 1;
            } else if ((data->status & BAL_KACCHE_SAUL_KADA_DROP) != 0) {
                self->velocity.y = 0;
                self->acceleration.y = 64;
                self->phase++;
                self->airborne = 1;
            }
            break;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
            self->velocity.y += self->acceleration.y;
            collision = MoveEntityWithMapCollision((struct EntityBody *)self);
            if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
                data->status &= ~(BAL_KACCHE_SAUL_KADA_HANGING | BAL_KACCHE_SAUL_KADA_DROP);
                self->animation = 7;
                self->phase++;
                PlaySoundAt(SOUND_BAL_KACCHE_LAND, &self->position.coordinates);
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->phase = 0;
                self->animation = 0;
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800F3CF0 */
uint32_t BalKacche_SaulKada_MoveWithCollision(Actor *self)
{
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    int result;
    uint8_t savedIndex;
    uint32_t collision;
    collision = 0;
    savedIndex = 0;
    if ((data->status & 2) != 0) {
        savedIndex = self->index;
        self->index = 0x10;
    }
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 1;
        }
    }
    result = GetEntityFloorHeight(self);
    if (result - self->position.components.y.parts.units < 32) {
        self->position.components.y.parts.units = (short)result - 32;
    }
    if ((data->status & 2) != 0) {
        self->index = savedIndex;
    }
    return collision;
}

/* 0x800F2E5C */
void UpdateBalKacche_SaulKada(Actor *self)
{
    BalKaccheSaulKadaData *data = BAL_KACCHE_SAUL_KADA_DATA(self);
    signed char index;
    EntityStats *stats;
    ShortVector onPart;
    uint16_t hitPoint[4];
    stats = g_entityStats[self->type] + self->variant * 2 + self->statsRow;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_balKaccheSaulKadaStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    for (index = 0; index < 2; index++) {
        HitRecord *hit = &data->hits[index];
        hit->x = self->previousPosition.x.parts.units;
        hit->z = self->previousPosition.z.parts.units;
        hit->flags = 0;
    }
    if ((data->status & BAL_KACCHE_LIFTED) == 0) {
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 0, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[0],
                     ((uint32_t)self->index << 24 | HIT_CLASS_ENEMY) | stats->hitStrength << 9 | 0x19,
                     stats->contactDamage | HIT_BODY);
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 3, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[1],
                     ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY)) | stats->hitStrength << 9 |
                         0x19,
                     stats->contactDamage | HIT_BODY);
    } else {
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 0, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[0],
                     ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200000)) | stats->hitStrength << 9 | 0x19,
                     stats->contactDamage | HIT_FROM_PLAYER);
        onPart.x = 0;
        onPart.y = 0;
        onPart.z = 0;
        TransformPointByModelPart(self, 3, &onPart, hitPoint);
        AddHitSphere(hitPoint, &data->hits[1],
                     ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x200000)) | stats->hitStrength << 9 | 0x19,
                     stats->contactDamage | HIT_FROM_PLAYER);
    }
}

/* 0x80100AF0 */
CollisionShape g_balKaccheSaulKadaCollisionShape = {
    -80, 80, -80, 0, -80, 240,
};
