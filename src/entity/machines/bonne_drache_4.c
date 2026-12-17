#include "ps1_libc.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F1284 */
void BonneDrache_TurnTowardHeading(Model *self)
{
    int delta;
    int target;
    short speed;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    target = (signed char)data->climb * 4;
    delta = ShortestAngleDelta12(self->rotation.pitch, target);
    if ((uint32_t)(delta + 8) < 16) {
        self->rotation.pitch = target;
    } else {
        self->rotation.pitch += (delta > 0) ? 8 : -8;
    }
    if ((data->statusData.bytes.status & BONNE_DRACHE_NO_BANKING) == 0) {
        delta = ShortestAngleDelta12(self->rotation.heading, self->previousRotation.heading);
        speed = self->velocity.z;
        if (speed != 0) {
            self->travelHeadingData.turnStep = delta * (abs(speed >> 6) + 2);
        } else {
            self->travelHeadingData.turnStep = delta * 2;
        }
        target = self->travelHeadingData.turnStep;
        delta = ShortestAngleDelta12(self->rotation.roll, target);
        if ((uint32_t)(delta + 8) < 16) {
            self->rotation.roll = target;
            return;
        }
        self->rotation.roll += (delta > 0) ? 8 : -8;
    }
}
