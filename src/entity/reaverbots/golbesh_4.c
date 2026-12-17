#include "player_views.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "golbesh_horokko.h"
#include "model_state_views.h"
#include "reaverbot_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E9EB4 */
void Golbesh_WaitForPlayer(Actor *self)
{
    int outOfRange;
    int distance;
    GolbeshData *data = GOLBESH_DATA(self);
    PlayerValues *player = PLAYER_DATA(&g_player);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            ENTITY_START_PHASE(self, 1);
            Golbesh_SetLowModeBits(self, 0);
            data->canTurn = 1;
            Golbesh_SetGuardStance(self);
            return;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if ((data->mode & GOLBESH_STARTED) == 0) {
                outOfRange = CheckOutsideViewOrRange((struct EntityBody *)self, (struct EntityBody *)player, 256, 1500);
                if (outOfRange == 0) {
                    self->animation = 0;
                    ENTITY_START_PHASE(self, 3);
                }
                distance = GetDistanceXZ(&player->player.position.coordinates, &self->position.coordinates);
                if (distance < 384) {
                    self->animation = 0;
                    ENTITY_START_PHASE(self, 3);
                    return;
                }
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                Golbesh_CheckPlayerInRange(self);
                Golbesh_ClearMode(self);
            }
    }
}
