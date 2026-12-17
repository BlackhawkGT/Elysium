#include "callbacks_entity.h"
#include "drill_arm_spin_work.h"
#include "koni_states.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "galgalfummi_pose_work.h"
#include "koni.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "roll.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "wrapped_weapon_updates.h"

/* 0x800ED184 */
uint32_t Roll_CalincaTundra_TakeHit(Actor *self)
{
    uint32_t hit;
    int hitsLeft;
    RollTundraData *data = ROLL_TUNDRA_DATA(self);
    int died;
    int lifeLost;
    uint32_t value;
    hit = data->hit.flags;
    value = hit & HIT_DAMAGE;
    if (value != 0) {
        lifeLost = 0;
        if ((hit & (HIT_BODY | HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) {
            data->fallHeadingData.timer = data->hitHeading;
            self->tint = ENTITY_TINT_FLASH;
            if ((hit & HIT_HEAVY) != 0) {
                AdjustUpgradeCostMeter(-100);
                SetGameFlag(FLAG_ROLL_HIT_IN_THIS_STAGE);
                SetGameFlag(FLAG_ROLL_HIT_IN_CALINCA_TUNDRA);
                data->hitsLeft = 1;
                lifeLost = value;
            } else if ((hit & HIT_FROM_PLAYER) != 0) {
                AdjustUpgradeCostMeter(-100);
                SetGameFlag(FLAG_ROLL_HIT_IN_THIS_STAGE);
                SetGameFlag(FLAG_ROLL_HIT_IN_CALINCA_TUNDRA);
                lifeLost = value;
            }
            hitsLeft = data->hitsLeft - 1;
            data->hitsLeft = hitsLeft;
            if ((signed char)hitsLeft != 0) {
                value = 1;
            } else {
                data->hitsLeft = 3;
                value = 2;
            }
        }
        died = AddEntityLife(self, -lifeLost);
        if (died != 0) {
            AdjustUpgradeCostMeter(-1000);
            SetGameFlag(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART);
            SetGameFlag(FLAG_ROLL_KNOCKED_OUT_IN_CALINCA_TUNDRA);
        }
        return value;
    }
    if ((hit & HIT_WATER) != 0) {
        return 3;
    }
    return 0;
}

/* 0x800F124C */
void UpdateKoni(Actor *self)
{
    KoniData *data = KONI_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_koniStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    if (self->animation == 9) {
        g_poseParts[0].heading += data->spin;
    } else {
        data->spin = 0;
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 96, 192, 0);
    }
}
