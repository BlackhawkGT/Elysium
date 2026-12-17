#include "game_functions.h"
#include "entity.h"
#include "game_globals.h"
#include "flag_names.h"
#include "player.h"
#include "entity_stats.h"
#include "hit_record.h"
#include "bola_kon.h"
#include "pose.h"
#include "bola_states.h"
#include "struct_copies.h"
#include "model_part_transform_views.h"

/* 0x800F1BC8 */
void UpdateBola_Variant0(Actor *self)
{
    BolaData *data = BOLA_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    PaddedShortVector a;
    PaddedShortVector b;
    EntityStats *stats;
    uint32_t hitOptions;
    uint32_t attackKind;
    uint32_t attack;
    uint32_t noLockOn;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bolaVariant0States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else if (self->animation != 7) {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 31);
    }
    g_poseParts[1].pitch += self->headPitchData.headPitch;
    UpdateAnimationRootTransform(self);
    data->hitData.hit.flags = 0;
    data->hitData.hit.x = self->previousPosition.x.parts.units;
    data->hitData.hit.z = self->previousPosition.z.parts.units;
    hitOptions = data->status;
    if ((self->flags & ENTITY_VISIBLE) && !(hitOptions & BOLA_NO_HIT_SHAPES)) {
        stats = g_entityStats[self->type];
        a.x = b.x = self->position.components.x.parts.units;
        a.z = b.z = self->position.components.z.parts.units;
        a.y = self->position.components.y.parts.units - 180;
        b.y = self->position.components.y.parts.units - 64;
        attackKind = (hitOptions & BOLA_ARMORED) ? 0x200000 : 0x20000;
        attack = stats->contactDamage;
        if (hitOptions & BOLA_HARMLESS) {
            attackKind = 0x10000;
            attack = 0;
        }
        if (hitOptions & BOLA_NO_LOCK_ON) {
            noLockOn = 1;
        } else {
            noLockOn = 0;
        }
        AddHitCapsule(&a.x, 8, &b.x, 8, &data->hitData.hit,
                      (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | (noLockOn << 19) | 0x1e00, attackKind | attack);
        if (hitOptions & BOLA_ARM_ATTACK) {
            b.x = 0;
            b.y = 16;
            b.z = -48;
            TransformPointByModelPart(self, 3, &b.x, &a.x);
            AddHitSphere(&a.x, &data->armHit, (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | 0x600008,
                         stats->attackDamage | HIT_KNOCKDOWN | HIT_ATTACK | HIT_NO_DANGER_WARNING);
        }
        AddShadow((EntityBody *)self, 96, 256, 0);
    }
}
