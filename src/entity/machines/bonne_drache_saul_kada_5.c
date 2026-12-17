#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "player_struct.h"
#include "main_resource_bits.h"

/* 0x800F0288 */
void BonneDrache_SaulKada_WaitForPlayer(Model *self)
{
    int distanceToPlayer;
    int trigger;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->statusData.bytes.status = 0xe0;
            data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            distanceToPlayer = GetEntityDistance((struct EntityBody *)player, (struct EntityBody *)self);
            trigger = distanceToPlayer < 10000;
            if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
                trigger = IsStageFlagSet((signed char)self->spawn.settings.spawnSetting2);
            }
            if (trigger == 0 && (data->statusData.bytes.moveFlags & 2) != 0) {
                return;
            }
            ENTITY_START_PHASE(self, 2);
        case 2:
            ResetBonneDracheMotion(self);
            data->statusData.bytes.status &= ~BONNE_DRACHE_NO_LOCK_ON;
            if ((uint32_t)(ShortestAngleDelta12(self->rotation.heading, GetHeadingTo(&player->position.coordinates,
                                                                                     &self->position.coordinates)) +
                           ANGLE_45) <= ANGLE_90) {
                self->step = 6;
                ENTITY_RESET_PHASE(self);
            } else {
                ENTITY_START_PHASE(self, 3);
            }
            return;
        case 3:
            self->acceleration.y = -16;
            data->climb = 0;
            data->flags |= 4;
            ENTITY_START_PHASE(self, 4);
        case 4:
            if (BonneDrache_OscillateNearPlayerHeight(self, 512) != 0) {
                BonneDrache_ChooseNextState(self);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    }
}
