#include "geetz_battle_damage_calls.h"
#include "geetz_battle_state_calls.h"
#include "balfura_geetz_gatz_data.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "geetz_calls.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "balfura_callbacks.h"


/* 0x800EC334 */
void GeetzBattle_SpawnRisingSmokePairEvery10Frames(Actor *self)
{
    GeetzSideParts *linkedData;
    linkedData = BALFURA_BOSS_DATA(self)->sideParts;
    linkedData->smokeTimer--;
    if (linkedData->smokeTimer == 0) {
        Geetz_SpawnRisingSmoke((EntityBody *)self, 0, 0x16);
        Geetz_SpawnRisingSmoke((EntityBody *)self, 14, 0x16);
        linkedData->smokeTimer = 10;
    }
}

/* 0x800F8030 */
void Balfura_Die(Actor *self)
{
    BalfuraData *data = BALFURA_DATA(self);
    Model *model;
    data->timer--;
    if (data->timer == 0) {
        RemoveActor(self);
        return;
    }
    if (data->timer == 19) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 7;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.value = self->position.components.x.value;
            model->position.components.y.value = self->position.components.y.value;
            model->position.components.z.value = self->position.components.z.value;
            model->spawn.values.spawnValue = 128;
            model->spawn.values.spawnValue2 = 0;
        }
        DropPickups(&self->position.coordinates, (uint32_t)data->stats->dropTable);
        self->flags &= ~ENTITY_VISIBLE;
    }
    AddBalfuraHitSphere(self);
}

/* 0x800EB81C */
void GeetzBattle_TakeDamage(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    short lifeBefore;
    GeetzSideParts *linkedData;
    short value;
    int damage;
    int died;
    linkedData = data->sideParts;
    lifeBefore = self->life;
    damage = 0;
    if ((linkedData->hit.flags & HIT_FROM_PLAYER) != 0) {
        damage = linkedData->hit.flags & HIT_DAMAGE;
        self->tint = ENTITY_TINT_FLASH;
    }
    if (damage == 0) {
        data->statusData.status &= ~GEETZ_HURT;
        value = linkedData->pendingDamage;
        if (value > 32) {
            damage = 32;
            linkedData->pendingDamage = value - 32;
        } else {
            damage = value;
            linkedData->pendingDamage = 0;
        }
    } else {
        data->statusData.status |= GEETZ_HURT;
        if (32 < damage) {
            damage = 32;
        }
        linkedData->pendingDamage = 0;
    }
    if (((data->statusData.status & (GEETZ_BELOW_QUARTER_LIFE | GEETZ_ON_GROUND)) != GEETZ_BELOW_QUARTER_LIFE) &&
        ((data->statusData.status & (GEETZ_DEFEATED | GEETZ_BELOW_HALF_LIFE)) == 0) && (damage != 0)) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= GEETZ_DEFEATED;
        } else {
            value = *(short *)&self->maxLife >> 1;
            if (((short)self->life <= value) && (lifeBefore > value)) {
                data->statusData.status |= GEETZ_BELOW_HALF_LIFE;
                GeetzBattle_SpawnExplosion(self);
            }
            value = *(short *)&self->maxLife >> 2;
            if (((short)self->life <= value) && (lifeBefore > value)) {
                PlaySoundAt(SOUND_GEETZ_PAIN_CRY, 0);
                data->statusData.status |= GEETZ_BELOW_QUARTER_LIFE;
            }
        }
    }
    linkedData->flinchDamage += (short)damage;
    if (128 < linkedData->flinchDamage) {
        data->statusData.status |= GEETZ_FLINCHED;
        linkedData->flinchDamage = 0;
        return;
    }
    data->statusData.status &= ~GEETZ_FLINCHED;
}

/* 0x800EAFB4 */
void GeetzBattle_FireGroundShockwaveBarrage(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts = data->sideParts;
    int i;

    switch (self->phase) {
        case 0:
            PlaySoundAt(0x2a8, 0);
            PlaySoundAt(SOUND_GEETZ_SHOCKWAVE_BARRAGE_START, 0);
            data->timer = 50;
            data->shotCount = 0;
            ++self->phase;
            break;
        case 1:
            --data->timer;
            if ((signed char)self->spawn.settings.spawnSetting < 31) {
                ++self->spawn.settings.spawnSetting;
            }
            if ((signed char)self->spawn.settings.spawnSetting2 > 8) {
                --self->spawn.settings.spawnSetting2;
            }
            if (data->timer == 16) {
                i = 0;
                do {
                    parts->shockwavePoints[i].position.x = self->position.components.x.parts.units;
                    parts->shockwavePoints[i].position.y = -720;
                    parts->shockwavePoints[i].position.z = self->position.components.z.parts.units;
                    MoveShortPositionAtHeading(&parts->shockwavePoints[i].position.x, data->headingToTarget, 0, 0,
                                               -0x10000 - (i << 13));
                    ++i;
                } while (i < 5);
            }
            if (data->timer <= 16 && (data->timer & 3) == 0) {
                PlaySoundAt(0x2a9, 0);
                GeetzBattle_SpawnGroundShockwaveAtPoint(self, data->shotCount);
                ++data->shotCount;
                if (data->timer == 0) {
                    ++self->phase;
                }
            }
            break;
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting2 < 16) {
                ++self->spawn.settings.spawnSetting2;
            }
            if ((signed char)self->spawn.settings.spawnSetting > 16) {
                --self->spawn.settings.spawnSetting;
                return;
            }
            data->statusData.status &= ~GEETZ_FIRE_SHOCKWAVES;
            break;
    }
}
