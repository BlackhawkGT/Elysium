#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_pool_allocation_views.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "juraid.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "wrapped_weapon_updates.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

/* 0x800E90A8 */
void Juraid_SpawnModelAtRandomPart(Actor *self)
{
    JuraidData *data = (JuraidData *)&self->data;
    PartPosition *partPosition;
    Model *model;
    if (self->phase == 0) {
        self->phase = 1;
        NEXT_RANDOM2();
        partPosition = GetModelPartPosition(self, g_randomSeed & 7);
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 7;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = partPosition->x;
            model->position.components.y.parts.units = partPosition->y;
            model->position.components.z.parts.units = partPosition->z;
            NEXT_RANDOM2();
            model->spawn.values.spawnValue = (g_randomSeed & 3) * 0x10 + 0x40;
            model->spawn.values.spawnValue2 = 1;
            self->tint = 0x421f;
        }
        data->timer = 4;
    }
    if (data->goalHeading * 4 + (int)data->timer < 25) {
        self->spawn.settings.spawnSetting3 = 1;
    }
    data->timer--;
    if (data->timer == 0) {
        data->goalHeading--;
        if (data->goalHeading != 0) {
            self->phase = 0;
            return;
        }
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E99EC */
void Juraid_RemoveChildUnits(Actor *self)
{
    JuraidData *data = JURAID_DATA(self);
    uint8_t *unitId;
    uint32_t count;
    uint32_t previousIndex;
    Unit *unit;
    unitId = (uint8_t *)&data->hasChildUnits;
    count = 1;
    do {
        if (*unitId != 0) {
            unit = &UNIT_POOL_ENTRIES[*unitId - UNIT_FIRST_INDEX];
            if ((unit->flags & ENTITY_ACTIVE) != 0) {
                RemoveUnit(unit);
            }
        }
        unitId++;
        previousIndex = count;
        count--;
    } while (previousIndex != 0);
    data->hasChildUnits = 0;
}

/* 0x800E92E0 */
void Juraid_SetHitSpheres(Actor *self)
{
    EntityStats *stats;
    JuraidData *data;
    PartPosition *partPosition;
    uint32_t mode;
    uint32_t attack;
    uint32_t noLockOn;
    ShortVector sphereCenter;
    stats = g_entityStats[self->type] + self->statsRow;
    data = (JuraidData *)&self->data;
    data->hit.flags = 0;
    data->secondHit.flags = 0;
    if (self->life >= 0) {
        mode = HIT_BODY;
        attack = stats->contactDamage;
    } else {
        mode = HIT_TOUCH;
        attack = 0;
    }
    noLockOn = (signed char)self->spawn.settings.spawnSetting3 != 0 ? HIT_NO_LOCK_ON : 0;
    partPosition = GetModelPartPosition(self, 0);
    sphereCenter.x = partPosition->x;
    sphereCenter.y = partPosition->y - 48;
    sphereCenter.z = partPosition->z;
    AddHitSphere(&sphereCenter.x, &data->hit,
                 (uint32_t)self->index << 24 | ((noLockOn | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x14, mode | attack);
    partPosition = GetModelPartPosition(self, 7);
    sphereCenter.x = partPosition->x;
    sphereCenter.y = partPosition->y + 64;
    sphereCenter.z = partPosition->z;
    AddHitSphere(&sphereCenter.x, &data->secondHit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400018),
                 mode | attack);
    data->secondHit.x = sphereCenter.x;
    data->secondHit.z = sphereCenter.z;
    if (data->attackSphere != 0) {
        partPosition = GetModelPartPosition(self, 2);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        partPosition = GetModelPartPosition(self, 3);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        partPosition = GetModelPartPosition(self, 5);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        partPosition = GetModelPartPosition(self, 6);
        AddHitSphere(&partPosition->x, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x400014),
                     mode | stats->attackDamage);
        data->attackSphere = 0;
    }
    partPosition = GetModelPartPosition(self, 0);
    data->hit.x = partPosition->x;
    data->hit.z = partPosition->z;
}