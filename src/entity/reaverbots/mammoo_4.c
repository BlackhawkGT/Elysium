#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mammoo.h"
#include "mammoo_pits_steps.h"
#include "mammoo_actions.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player_position_words.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "world_map_work_view.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "sound_names.h"

/* 0x800F05F8 */
uint32_t Mammoo_ApplyDamage(Actor *self)
{
    uint8_t status;
    signed char hitCount;
    int died;
    int damage;
    MammooData *data = (MammooData *)&self->data;
    uint16_t *tint = (uint16_t *)&self->tint;
    status = data->work.charger.status & ~MAMMOO_STAGGER_HIT;
    data->work.charger.status = status;
    damage = data->hit.flags & HIT_DAMAGE;
    if (((data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK)) != 0) && (damage != 0)) {
        data->work.charger.status = status | MAMMOO_HIT;
        *tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            return 0xffffffff;
        }
        if (0 <= data->work.charger.hitCount) {
            hitCount = data->work.charger.hitCount + 1;
            data->work.charger.hitCount = hitCount;
            if ((32 <= damage) || (hitCount >= 8)) {
                data->work.charger.hitCount = -16;
                data->work.charger.status |= MAMMOO_STAGGER_HIT;
            }
        }
        return 1;
    }
    return 0;
}

/* 0x800EF27C */
void Mammoo_Variant0_MoveAroundNeighbor(Actor *self)
{
    int currentPhase;
    int choice;
    int strayed;
    EntityBody *entity;
    int result;
    MammooData *data = MAMMOO_DATA(self);
    entity = (EntityBody *)GetEntityFromLink((uint32_t)data->work.charger.nearbyLink);
    currentPhase = self->phase;
    choice = data->work.charger.nearbyLink;
    strayed = 0;
    switch ((uint8_t)currentPhase) {
        case 0:
            data->work.charger.timer = 120;
            ChooseRelativeMoveDirection(self, &data->work.charger.nearbyLink);
            if ((data->work.charger.status & MAMMOO_CHARGING) != 0) {
                self->animation = 9;
                self->turnSpeed = 112;
            } else {
                self->animation = 8;
                self->turnSpeed = 64;
            }
            if ((choice & RELATIVE_MOVE_FLANK) != 0) {
                result = GetFlankHeading(self, entity, &data->work.charger.nearbyLink, 512);
                data->work.charger.goalHeading = (short)result;
            } else {
                data->work.charger.goalHeading = self->rotation.heading;
            }
            self->phase++;
            break;
        case 1:
            result =
                TurnEntityToward((struct EntityBody *)self, (int)data->work.charger.goalHeading, (int)self->turnSpeed);
            if (result != 0) {
                break;
            }
            if ((data->work.charger.status & MAMMOO_CHARGING) != 0) {
                self->velocity.z = -960;
                self->animation = 1;
            } else {
                self->velocity.z = -512;
                self->animation = 2;
            }
            self->phase++;
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            break;
    }
    if ((((signed char)entity->flags == 0) ||
         (2048 <
          ((int)entity->position.components.x.parts.units - (int)self->position.components.x.parts.units) + 1024U)) ||
        (2048 <
         ((int)entity->position.components.z.parts.units - (int)self->position.components.z.parts.units) + 1024U)) {
        strayed = 1;
    }
    data->work.charger.timer--;
    if (data->work.charger.timer == 0) {
        strayed = 1;
    }
    if (strayed) {
        if ((choice & 8) != 0) {
            self->velocity.z = -160;
            self->animation = 3;
            self->step = 7;
            ENTITY_RESET_PHASE(self);
        } else {
            Mammoo_JumpWhenPlayerNear(self);
        }
    }
    result = Mammoo_Variant0_StickToFloor(self, 2);
    if (result == 2) {
        self->velocity.z = 256;
        self->animation = 5;
        ENTITY_RESET_PHASE(self);
        result = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)&g_player, 384, 2560);
        if (result == 1) {
            self->step = 5;
        } else {
            self->step = 10;
        }
        StartCameraShakeAt(24576, 1280, 0, 1536, &self->position.coordinates);
        return;
    }
    if (result == 1) {
        self->acceleration.y = 96;
        self->velocity.y = 0;
        self->animation = 2;
        self->step = 6;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F0318 */
void Mammoo_Variant4_TurnBackHome(Actor *self)
{
    MammooData *data = MAMMOO_DATA(self);
    short turnRate;
    int turnLeft;
    switch (self->phase) {
        case 0:
            self->animation = 9;
            self->phase++;
            break;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->work.home.heading, (int)self->turnSpeed);
            turnRate = self->turnSpeed;
            if ((uint32_t)(turnLeft + turnRate) < (uint32_t)(turnRate * 2)) {
                self->animation = 7;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800EF844 */
void Mammoo_CalincaRuinsPits_Stagger(Actor *self)
{
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        Mammoo_CalincaRuinsPits_ChooseHeadingOrLeap(self);
    }
}
