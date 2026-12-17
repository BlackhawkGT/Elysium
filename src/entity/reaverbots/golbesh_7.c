#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "golbesh_horokko.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "effects_small.h"
#include "fixed_point.h"
#include "game_macros.h"
#include "giwan_controller_steps.h"
#include "giwan_kuruguru.h"
#include "models_props.h"
#include "player_position_words.h"
#include "wrapped_weapon_updates.h"

/* 0x800EA280 */
void Golbesh_TurnToHeadingThenMove(Actor *self)
{
    int blockingSide;
    short angle;
    HorokkoData *data = HOROKKO_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        data->turnSpeed = (signed char)self->spawn.settings.spawnSetting2;
        ENTITY_START_PHASE(self, 1);
        self->animation = 1;
    }
    if (self->rotation.heading != self->moveHeading) {
        if (ApproachMagnitude(&self->velocity.z, -16, 0) != 0) {
            self->velocity.z = 0;
            if ((unsigned)(TurnEntityToward((struct EntityBody *)self, self->moveHeading, 64) + 64) <= 128) {
                self->rotation.heading = self->moveHeading;
            }
        }
    } else {
        if (ApproachMagnitude(&self->velocity.z, -16, 576) != 0) {
            self->velocity.z = -576;
            self->subPhase = 0;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (((self->position.components.x.parts.units >> 9) != (self->previousPosition.x.parts.units >> 9) ||
         (self->position.components.z.parts.units >> 9) != (self->previousPosition.z.parts.units >> 9)) &&
        --data->turnSpeed < 0) {
        self->subPhase = 1;
        self->moveHeading = (uint16_t)(self->moveHeading + ANGLE_180) & ANGLE_MASK;
        data->turnSpeed = (int32_t)((uint32_t)self->spawn.settings.spawnSetting2 << 24) >> 23;
        return;
    }
    if (self->subPhase == 0) {
        angle = self->moveHeading;
        if (angle & 0x400)
            blockingSide = 1;
        else
            blockingSide = 2;
        if ((data->contact & 3) == blockingSide) {
            self->subPhase = 1;
            self->velocity.z = 0;
            self->moveHeading = (self->moveHeading + ANGLE_180) & ANGLE_MASK;
            data->turnSpeed = (int32_t)((uint32_t)self->spawn.settings.spawnSetting2 << 24) >> 23;
        }
    }
}

/* 0x800EBA3C */
void Giwan_RecoilFromFrontHit(Actor *self)
{
    int turnLeft;
    uint32_t turnTowardPlayer;
    int turnRate;
    GiwanData *data = GIWAN_DATA(self);
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            data->status |= GIWAN_NO_DAMAGE;
            if ((data->status & GIWAN_ALERTED) == 0) {
                self->animation = 9;
            } else {
                self->animation = 10;
            }
            Giwan_ClearVelocity(self);
            data->modeData.mode = 0;
            Giwan_ScaleParts(self, 64);
            if (data->units == 0) {
                Giwan_SpawnChildUnits(self);
            }
            Giwan_SetChildUnitsMode(self, 0);
            return;
        case 1:
            if ((signed char)self->animationEvents != 0) {
                self->velocity.z = -96;
            } else {
                self->velocity.z = 0;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 2);
                data->status &= ~GIWAN_NO_DAMAGE;
                return;
            }
            break;
        case 2:
            ENTITY_START_PHASE(self, 3);
            self->animation = 3;
            data->modeData.mode = 2;
            data->status |= GIWAN_ALERTED | GIWAN_RESET_LOST_SIGHT;
            data->targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            self->turnSpeed = 64;
        case 3:
            turnRate = (int)self->turnSpeed;
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->targetHeading, turnRate);
            if (((uint32_t)(turnLeft + turnRate) <= (uint32_t)(turnRate * 2)) ||
                (turnTowardPlayer = Giwan_GetTurnTowardPlayer(self, 768), turnTowardPlayer == 0)) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}
