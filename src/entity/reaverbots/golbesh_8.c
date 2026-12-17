#include "ps1_libc.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "golbesh_horokko.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_views.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "wrapped_weapon_updates.h"
void Golbesh_FireByPattern();


/* 0x800EA514 */
void Golbesh_SweepFire(Actor *self)
{
    GolbeshData *data = GOLBESH_DATA(self);
    int dist;
    switch (self->subPhase) {
        case 0:
            self->animation = 16;
            self->turnSpeed = 64;
            if (self->statsRow == 1) {
                self->turnSpeed = 48;
            }
            data->loopsLeft = (uint8_t)(512 / abs(self->turnSpeed));
            self->moveHeading = 1;
            self->subPhase = 1;
        case 1:
            self->rotation.heading += self->turnSpeed;
            if (--data->loopsLeft == 0) {
                data->loopsLeft = (uint8_t)(1024 / abs(self->turnSpeed));
                self->turnSpeed = -self->turnSpeed;
            }
            break;
    }
    Golbesh_FireByPattern(self);
    dist = GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates);
    if (dist < 800) {
        ENTITY_START_PHASE(self, 1);
    }
    if (data->targetHeading == 0) {
        if (dist > 1600) {
            ENTITY_START_PHASE(self, 3);
            Golbesh_RaiseGuardIfShotAt(self);
            return;
        }
    } else {
        data->targetHeading--;
    }
    Golbesh_RaiseGuardIfShotAt(self);
}
