#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "entity_stats.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "player.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "life_and_energy.h"
#include "glyde_tochka_targeting.h"

/* 0x800F0B04 */
uint32_t GlydeTochka_TakeDamage(Actor *self)
{
    int lifeLost;
    int died;
    uint32_t damage;
    damage = GLYDE_TOCHKA_DATA(self)->hit.flags & HIT_DAMAGE;
    if (damage != 0) {
        lifeLost = 0;
        if ((GLYDE_TOCHKA_DATA(self)->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            self->tint = ENTITY_TINT_FLASH;
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
            lifeLost = damage;
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800F096C */
void GlydeTochka_ExplodeAndDropPickups(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    short timer;
    Model *model;
    GlydeTochkaData *data = GLYDE_TOCHKA_DATA(self);
    self->tint = ENTITY_TINT_FLASH;
    if (self->phase == 0) {
        self->phase = 1;
        if ((signed char)self->airborne == 0) {
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            data->extra.timer = 20;
        } else {
            data->extra.timer = 8;
        }
        self->acceleration.y = 64;
        CountEnemyDefeat();
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 8;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = self->position.components.x.parts.units;
            model->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            model->position.components.z.parts.units = self->position.components.z.parts.units;
            model->spawn.values.spawnValue = 48;
            model->spawn.values.spawnValue2 = data->extra.timer;
        }
    }
    if ((data->extra.timer & 1) != 0) {
        self->tint = 0x4214;
    }
    if (data->extra.timer < 5) {
        data->status |= GLYDE_TOCHKA_NO_LOCK_ON;
    }
    timer = data->extra.timer - 1;
    data->extra.timer = timer;
    if (timer == 0) {
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        RemoveActor(self);
    }
}

/* 0x800EFD58 */
void UpdateGlydeTochka(Actor *self)
{
    GlydeTochkaData *data;
    int status;
    EntityStats *stats;
    int shotKind;
    uint32_t noLockOn;
    ShortVector sphereCenter;
    self->previousAnimation = self->animation;
    data = GLYDE_TOCHKA_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    data->shotSide = 0;
    g_glydeTochkaStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        g_poseParts[1].pitch += self->moveHeading;
        UpdateAnimationRootTransform(self);
        shotKind = data->shotSide;
        if (shotKind == 1) {
            GlydeTochka_FireArcShot(self, data->arcShotTarget);
        } else if (shotKind > 0) {
            if (shotKind < 4) {
                GlydeTochka_FireAlternatingShot(self, data->aimPitch + data->extra.timer);
            }
        }
        stats = g_entityStats[self->type];
        status = (signed char)data->status;
        sphereCenter.x = self->position.components.x.parts.units;
        sphereCenter.y = self->position.components.y.parts.units - 50;
        sphereCenter.z = self->position.components.z.parts.units;
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((status & 1U) == 0) {
            noLockOn = ((status & GLYDE_TOCHKA_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
            if (self->state != 2) {
                AddHitSphere(&sphereCenter.x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x37,
                             stats->contactDamage | HIT_BODY);
            } else {
                AddHitSphere(&sphereCenter.x, &data->hit,
                             (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x37,
                             HIT_TOUCH);
            }
        }
    }
}
