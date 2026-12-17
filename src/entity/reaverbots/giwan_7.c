#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "giwan_controller_steps.h"
#include "giwan_kuruguru.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_glyde_gun.h"

/* 0x800EB2A8 */
void Giwan_ScalePartsAndPause(Actor *self)
{
    GiwanData *data = GIWAN_DATA(self);
    if (self->subPhase == 0) {
        if ((data->status & GIWAN_SKIP_ATTACK_PAUSE) == 0) {
            self->subPhase = 1;
            self->animation = 0;
            Giwan_ScaleParts(self, 64);
            Giwan_ClearVelocity(self);
            data->extra.timer = 30;
        } else {
            ENTITY_START_PHASE(self, 1);
            Giwan_PickTurnTowardPlayer(self);
            data->status &= ~GIWAN_SKIP_ATTACK_PAUSE;
            return;
        }
    }
    Giwan_ScaleParts(self, (data->extra.timer & 1) * 4 + 64);
    data->extra.timer--;
    if (data->extra.timer == 0) {
        Giwan_SetChildUnitsMode(self, 0);
        Giwan_ScaleParts(self, 64);
        ENTITY_START_PHASE(self, 1);
    }
}
