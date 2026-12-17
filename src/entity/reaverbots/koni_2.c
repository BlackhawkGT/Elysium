#include "frame_counter.h"
#include "entity.h"
#include "entity_stats.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "koni.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "life_and_energy.h"

/* 0x800F1500 */
void Koni_RunStep(Actor *self)
{
    KoniData *data;
    EntityStats *stats;
    uint8_t status;
    int lifeBefore;
    ShortVector sphereCenter;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    data = KONI_DATA(self);
    stats = &g_entityStats[self->type][self->subtype];
    data->wallHits = 0;
    if (self->animation == 1 && (self->animationFrame == 4 || self->animationFrame == 9)) {
        PlaySoundAt(SOUND_KONI_STEP, &self->position.coordinates);
    }
    if ((g_frameCounter & 3) == 0 && data->damageTaken != 0) {
        --data->damageTaken;
    }
    /* The second test reads wallHits and status as one word. */
    if ((data->hit.flags & HIT_FROM_PLAYER) && !(self->spawn.settings.spawnSetting4 & 0xc) &&
        !(data->status & KONI_DEFEATED)) {
        self->tint = ENTITY_TINT_FLASH;
        lifeBefore = self->life;
        if (AddEntityLife(self, -(data->hit.flags & HIT_DAMAGE)) != 0) {
            self->step = 2;
            self->phase = 0;
            data->status |= KONI_DEFEATED;
            CountEnemyDefeat();
        } else {
            data->damageTaken += lifeBefore - self->life;
            if (self->step != 7 && data->damageTaken > stats->hitRadiusData.damageLimit) {
                self->step = 7;
                self->phase = 0;
                data->damageTaken = 0;
            }
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    } else if ((*(uint32_t *)&data->wallHits & ((KONI_LIFTED | KONI_DEFEATED) << 8)) == 0) {
        if (self->spawn.spawnSettings & 0x0c000000) {
            data->status |= KONI_LIFTED;
            self->rotation.roll = 0;
            self->step = 11;
            self->phase = 0;
            self->spawn.settings.spawnSetting4 |= 1;
        } else if (TryPlayerLiftEntity(self, 0) != 0) {
            data->status |= KONI_LIFTED;
            self->step = 1;
            self->rotation.roll = 0;
            self->phase = 0;
            self->animation = 6;
            self->spawn.settings.spawnSetting4 |= 1;
        }
    }
    g_koniSteps[self->step](self);
    if (self->variant == 2 && !(data->status & KONI_DEFEATED) && !(self->spawn.settings.spawnSetting4 & 0xc) &&
        !(data->status & KONI_THROWN) && self->position.components.y.parts.units >= 48) {
        self->step = 2;
        self->phase = 0;
        data->status |= KONI_DEFEATED;
    }
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    status = data->status;
    data->hit.flags = 0;
    if (status & KONI_DEFEATED) {
        sphereCenter.x = self->position.components.x.parts.units;
        sphereCenter.y = self->position.components.y.parts.units - 88;
        sphereCenter.z = self->position.components.z.parts.units;
        if (self->spawn.settings.spawnSetting4 & 0x20) {
            AddHitSphere(&sphereCenter.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0x19)),
                         stats->stunDamage | (HIT_FROM_PLAYER | HIT_KNOCKDOWN));
        } else {
            AddHitSphere(&sphereCenter.x, &data->hit, self->index << 24 | (HIT_NO_LOCK_ON | 0x200019),
                         stats->stunDamage | (HIT_FROM_PLAYER | HIT_KNOCKDOWN));
        }
        return;
    }
    if (!(status & KONI_LIFTED)) {
        if (status & KONI_POUNCING) {
            sphereCenter.x = self->position.components.x.parts.units;
            sphereCenter.y = self->position.components.y.parts.units;
        } else {
            sphereCenter.x = self->position.components.x.parts.units;
            sphereCenter.y = self->position.components.y.parts.units - 88;
        }
        sphereCenter.z = self->position.components.z.parts.units;
        if (self->variant < 2) {
            AddHitSphere(&sphereCenter.x, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | ((uint32_t)stats->hitStrength << 9) | 0x19,
                         stats->contactDamage | HIT_BODY);
            return;
        }
        status = data->status;
        if (status & KONI_POUNCING) {
            AddHitSphere(&sphereCenter.x, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_OBJECT | ((uint32_t)stats->hitStrength << 9) | 0x19,
                         stats->contactDamage | (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            return;
        }
        if (status & KONI_THROWN) {
            if (self->spawn.settings.spawnSetting4 & 0x20) {
                AddHitSphere(&sphereCenter.x, &data->hit,
                             (uint32_t)self->index << 24 | HIT_CLASS_OBJECT | ((uint32_t)stats->hitStrength << 9) |
                                 0x19,
                             stats->contactDamage | (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            } else {
                AddHitSphere(&sphereCenter.x, &data->hit,
                             (uint32_t)self->index << 24 | 0x200000 | ((uint32_t)stats->hitStrength << 9) | 0x19,
                             stats->contactDamage | (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN));
            }
            return;
        }
        AddHitSphere(&sphereCenter.x, &data->hit,
                     (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | ((uint32_t)stats->hitStrength << 9) | 0x19,
                     stats->contactDamage | HIT_BODY);
    }
}
