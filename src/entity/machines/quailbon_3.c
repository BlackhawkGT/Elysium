#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_views.h"
#include "quailbon.h"
#include "quailbon_path.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "sound_names.h"
#include "quailbon_target_cells.h"

/* 0x800EE51C */
void Quailbon_DecideAttackRange(Actor *self, QuailbonData *data)
{
    int result;
    uint8_t *target;
    result = Quailbon_FindReachableTarget(self, data);
    if (result != 0) {
        return;
    }
    target = data->target;
    if ((data->status & QUAILBON_BUSY) == 0 &&
        (g_quailbonGrid[g_quailbonTargetCellX + g_quailbonTargetCellZ * 7] & 3) == 0) {
        result = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)target);
        if (result <= 768) {
            data->actionData.actionAndPhase = 4;
            return;
        }
        if (self->variant != 0 && result < 1280) {
            result = Quailbon_IsAlignedToGrid(self);
            if (result != 0) {
                data->actionData.actionAndPhase = 5;
                self->step = 11;
                ENTITY_RESET_PHASE(self);
            }
        }
    }
}

/* 0x800EEFC4 */
uint32_t Quailbon_TakeDamage(Actor *self)
{
    uint32_t hit;
    int value;
    Actor *target;
    int damage;
    int damageAmount;
    QuailbonData *data = QUAILBON_DATA(self);
    hit = data->hit.flags;
    if (self->turnSpeed != 0) {
        self->turnSpeed--;
    }
    damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        if (self->turnSpeed == 0) {
            self->turnSpeed = 90;
            PlaySoundAt(SOUND_QUAILBON_HURT, &self->position.coordinates);
        }
        if ((data->status & QUAILBON_CARRYING) != 0) {
            target = (Actor *)data->target;
            target->velocity.x = 0;
            target->velocity.y = 0;
            target->velocity.z = 0;
            target->spawn.settings.spawnSetting = 2;
            data->status &= ~QUAILBON_CARRYING;
        }
        self->tint = ENTITY_TINT_FLASH;
        damageAmount = damage;
        if ((hit & 0x7480000) != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            data->actionData.actionAndPhase = 0;
        }
        if ((hit & (HIT_FROM_PLAYER | HIT_HEAVY)) != 0 && data->target == 0) {
            data->target = (uint8_t *)&g_player;
        }
        value = AddEntityLife(self, -damageAmount);
        if (value != 0) {
            self->step = 6;
            ENTITY_RESET_PHASE(self);
            data->actionData.actionAndPhase = 0;
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800EF464 */
int IsGridCellBlocked(int cellX, int cellZ)
{
    if (cellX < 0 || cellX > 6 || cellZ < 0 || cellZ > 6) {
        return 1;
    }
    return g_quailbonGrid[cellX + cellZ * 7] != 0;
}
