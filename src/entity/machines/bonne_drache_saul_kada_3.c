#include "common_unit_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "machine_functions.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "world_units.h"
#include "main_resource_bits.h"

/* 0x800F03F8 */
void BonneDrache_SaulKada_WaitForPlayerThenStrafe(Model *self)
{
    int angleToPlayer;
    int trigger;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->statusData.bytes.status = 0xe4;
            data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            trigger = GetEntityDistance((struct EntityBody *)player, (struct EntityBody *)self) < 10000;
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
            self->acceleration.y = -16;
            data->climb = 0;
            data->flags |= 4;
            ENTITY_START_PHASE(self, 3);
        case 3:
            if (BonneDrache_OscillateNearPlayerHeight(self, 512) != 0) {
                angleToPlayer = ShortestAngleDelta12(
                    self->rotation.heading, GetHeadingTo(&player->position.coordinates, &self->position.coordinates));
                if ((unsigned)(angleToPlayer + 512) <= 1024) {
                    if (angleToPlayer >= 0) {
                        self->acceleration.x = -16;
                    } else {
                        self->acceleration.x = 16;
                    }
                    ENTITY_START_PHASE(self, 4);
                } else {
                    BonneDrache_ChooseNextState(self);
                }
            }
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            return;
        case 4:
            self->velocity.z = -1024;
            self->velocity.x = 0;
            ENTITY_START_PHASE(self, 5);
            self->targetZData.flightHeading = self->rotation.heading;
        case 5:
            self->velocity.x += self->acceleration.x;
            if ((uint16_t)(self->velocity.x + 512) >= 1024) {
                ENTITY_START_PHASE(self, 6);
            }
            BonneDrache_SaulKada_TurnTowardPlayer(self, 384, 16);
            MovePositionAtHeading(&self->position.coordinates, self->targetZData.flightHeading, self->velocity.x,
                                  self->velocity.y, 0);
            return;
        case 6:
            self->velocity.x -= self->acceleration.x;
            if (((self->velocity.x ^ self->acceleration.x) & 0x8000) != 0) {
                self->acceleration.x = 0;
                self->velocity.x = 0;
                self->velocity.z = 0;
                BonneDrache_ChooseNextState(self);
            }
            BonneDrache_SaulKada_TurnTowardPlayer(self, 384, 16);
            MovePositionAtHeading(&self->position.coordinates, self->targetZData.flightHeading, self->velocity.x,
                                  self->velocity.y, 0);
            return;
        default:
            return;
    }
}
